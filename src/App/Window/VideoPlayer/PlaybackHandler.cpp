#include "PlaybackHandler.hpp"
#include "glib.h"
#include <cstddef>
#include <optional>

static
std::vector<std::string> list_YT_urls = {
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

bool PlaybackHandler::set_uri(const std::string &uri) {
    duration->invalidate();
    current->invalidate();
    std::string url = uri;
    for (size_t i = 0; i < list_YT_urls.size(); i++)
        if (uri.starts_with(list_YT_urls[i])) {
            url = get_yt_url(uri).value();
            if (url.empty())
                return false;
        }
    g_object_set(playbin, "uri", url.c_str(), NULL);

    // Try to preroll (go to PAUSED state)
    GstStateChangeReturn ret = gst_element_set_state(playbin, GST_STATE_PAUSED);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        g_printerr("Failed to set pipeline to PAUSED for URI\n");
        return false;
    }

    // Wait up to 1 second for async completion
    GstState state2 = GST_STATE_NULL;
    GstState pending = GST_STATE_NULL;
    ret = gst_element_get_state(playbin, &state2, &pending, GST_SECOND);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        g_printerr("GStreamer failed to open URI\n");
        return false;
    }

    if (state2 < GST_STATE_READY) {
        g_printerr("URI not accepted (state: %s)\n", gst_element_state_get_name(state2));
        return false;
    }
    return true;
}

namespace {
    constexpr const char* RED    = "\x1b[31m";
    constexpr const char* YELLOW = "\x1b[33m";
    constexpr const char* CYAN   = "\x1b[36m";
    constexpr const char* RESET  = "\x1b[0m";
    constexpr const char* INDENT = "\t";
}

void PlaybackHandler::error_cb(GstBus */*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GError *err = nullptr;
    gchar *debug_info = nullptr;
    gst_message_parse_error(msg, &err, &debug_info);


    g_printerr("%sERROR:%s\n", RED, RESET);
    g_printerr("%s- source : %s\n", INDENT, GST_OBJECT_NAME(msg->src));
    g_printerr("%s- message: %s\n", INDENT, err ? err->message : "unknown");

    g_printerr("%s- debug  :\n", INDENT);
    std::vector<std::string> lines;
    std::istringstream stream(debug_info ? debug_info : "none");
    std::string line;
    while (std::getline(stream, line, '\n'))
        lines.push_back(line);

    for (const std::string& s : lines)
        g_printerr("%s%s%s\n", INDENT, INDENT, s.c_str());

    g_clear_error(&err);
    g_free(debug_info);

    /* set pipeline to READY so elements can report and cleanup */
    gst_element_set_state(pbh->playbin, GST_STATE_READY);
}

void PlaybackHandler::eos_cb(GstBus */*bus*/, GstMessage *, PlaybackHandler *pbh) {
    g_print("%s%sEnd-Of-Stream reached.%s\n", CYAN, INDENT, RESET);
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
        g_print("%sSTATE CHANGE:%s\n", YELLOW, RESET);
        g_print("%s- from: %s\n", INDENT, gst_element_state_get_name(old_state));
        g_print("%s- to:   %s\n", INDENT, gst_element_state_get_name(new_state));
        if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
            pbh->_signal_state_changed.emit();
    }
}


std::optional<std::string> PlaybackHandler::get_yt_url(std::string url) {
    const std::string& format = "best[ext=mp4][height<=1080][fps<=60][protocol=https]";
    std::string cmd = "yt-dlp -f '" + format + "' -g \"" + url + "\"";
    std::array<char, 4096> buffer{};
    std::string output;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);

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
