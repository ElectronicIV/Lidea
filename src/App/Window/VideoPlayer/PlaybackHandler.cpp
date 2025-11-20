#include <cstddef>
#include <format>
#include <optional>

#include <glib.h>
#include <string_view>

#include "PlaybackHandler.hpp"
#include "Logger.hpp"
#include "glib-object.h"
#include "gst/gstobject.h"
#include "gst/pbutils/gstdiscoverer.h"

static
std::array<std::string, 10> list_YT_urls = {
    "http://www.youtube.com/",
    "http://youtube.com/",
    "http://m.youtube.com/",
    "https://www.youtube.com/",
    "https://youtube.com/",
    "https://m.youtube.com/",
    "http://youtu.be/",
    "https://youtu.be/",
    "http://www.youtube-nocookie.com/",
    "https://www.youtube-nocookie.com/",
};

PlaybackHandler::PlaybackHandler(Glib::RefPtr<Gtk::Picture> videoArea, std::function<void()> on_state_changed) {
    _signal_state_changed.connect(on_state_changed);

    GstElement *sink = gst_element_factory_make("gtk4paintablesink", "gtk_sink");
    g_assert(sink);

    playbin = gst_element_factory_make("playbin", "player");
    g_assert(playbin);

    // setup VideoTime instances for duration and current position
    duration = std::make_unique<VideoTime>(&gst_element_query_duration, playbin);
    current  = std::make_unique<VideoTime>(&gst_element_query_position, playbin);

    // Set the video sink to the playbin
    g_object_set(playbin, "video-sink", sink, NULL);

    // Get the paintable from the sink and set it to the videoArea
    g_object_get(sink, "paintable", &paintable, NULL);
    g_assert(paintable);
    videoArea->set_paintable(Glib::wrap(paintable, true));

    // Bus setup
    bus = gst_element_get_bus(playbin);
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb),         this);
    g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb),           this);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);
}

PlaybackHandler::~PlaybackHandler() {
    if (disc)
        gst_object_unref(disc);
    if (info)
        gst_object_unref(info);
    if (sinfo)
        gst_object_unref(sinfo);
    if (playbin) {
        state_null();
        gst_object_unref(playbin);
        playbin = nullptr;
    }
    if (paintable) {
        g_object_unref(paintable);
        paintable = nullptr;
    }
}

bool PlaybackHandler::set_uri(std::string uri) {
    GError *err = nullptr;
    duration->invalidate();
    current->invalidate();
    {
    std::optional<std::string> url = uri;
    for (std::string s : list_YT_urls)
        if (uri.starts_with(s)) {
            url = get_yt_url(uri);
            if (!url)
                return false;
            if (url->empty())
                return false;
            uri = *url;
            break;
        }
    }
    if (disc)
        gst_object_unref(disc);
    if (info)
        gst_object_unref(info);
    if (sinfo)
        gst_object_unref(sinfo);
    disc = gst_discoverer_new(5 * GST_SECOND, &err);
    info = gst_discoverer_discover_uri(disc, uri.c_str(), &err);
    sinfo = gst_discoverer_info_get_stream_info(info);
    g_object_set(playbin, "uri", uri.c_str(), NULL);

    // Try to preroll (go to PAUSED state)
    GstStateChangeReturn ret = gst_element_set_state(playbin, GST_STATE_PAUSED);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        LOG_PERROR("Failed to set pipeline to PAUSED for URI {}", uri);
        return false;
    }

    // Wait up to 1 second for async completion
    GstState state2 = GST_STATE_NULL;
    GstState pending = GST_STATE_NULL;
    ret = gst_element_get_state(playbin, &state2, &pending, GST_SECOND);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        LOG_PERROR("GStreamer failed to open URI {}", uri);
        return false;
    }

    if (state2 < GST_STATE_READY) {
        LOG_PERROR("URI not accepted (state: {})", gst_element_state_get_name(state2));
        return false;
    }
    return true;
}

void PlaybackHandler::error_cb(GstBus */*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GError *err = nullptr;
    gchar *debug_info = nullptr;
    gst_message_parse_error(msg, &err, &debug_info);


    LOG_PERROR(
        "Playback error:\n"
        "\t- source :{}\n"
        "\t- message: {}\n",
            GST_OBJECT_NAME(msg->src),
            err ? err->message : "unknown");

    LOG_DEBUG("\t- debug info:\n");
    std::vector<std::string> lines;
    std::istringstream stream(debug_info ? debug_info : "none");
    std::string line;
    while (std::getline(stream, line, '\n'))
        lines.push_back(line);

    for (const std::string& s : lines)
        LOG_PDEBUG("\t\t{}\n", s);

    g_clear_error(&err);
    g_free(debug_info);

    /* set pipeline to READY so elements can report and cleanup */
    gst_element_set_state(pbh->playbin, GST_STATE_READY);
}

void PlaybackHandler::eos_cb(GstBus */*bus*/, GstMessage *, PlaybackHandler *pbh) {
    LOG_INFO("End-Of-Stream reached.");
    if(GST_IS_DISCOVERER_VIDEO_INFO(pbh->get_stream_info()) && gst_discoverer_info_get_duration(pbh->info) == 0) {
        pbh->seek(static_cast<gint64>(0));
        gst_element_set_state(pbh->playbin, GST_STATE_PLAYING);
        return;
    }
    if (pbh->loop) {
        pbh->seek(static_cast<gint64>(0));
        gst_element_set_state(pbh->playbin, GST_STATE_PLAYING);
        return;
    }
    gst_element_set_state(pbh->playbin, GST_STATE_READY);
}

void PlaybackHandler::state_changed_cb(GstBus */*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GstState old_state, new_state, pending_state;
    gst_message_parse_state_changed(msg, &old_state, &new_state, &pending_state);
    if (GST_MESSAGE_SRC(msg) == GST_OBJECT(pbh->playbin)) {
        pbh->state = new_state;
        LOG_PINFO(
            "STATE CHANGE:\n"
            "\t- from: {}\n"
            "\t- to:   {}\n",
            gst_element_state_get_name(old_state),
            gst_element_state_get_name(new_state)
        );
        if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
            pbh->_signal_state_changed.emit();
    }
}

std::optional<std::string> PlaybackHandler::get_yt_url(std::string url) {
    const std::string_view opts = "best[ext=mp4][height<=1080][fps<=60][protocol=https]";
    std::string cmd = std::format("yt-dlp -f '{}' -g '{}'", opts, url);
    std::array<char, 4096> buffer{};
    std::string output;

    std::unique_ptr<FILE, int(*)(FILE*)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe)
        return std::nullopt;

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
        output += buffer.data();

    if (output.empty())
        return std::nullopt;

    // Trim newline characters
    output.erase(output.find_last_not_of("\r\n") + 1);
    return output;
}
