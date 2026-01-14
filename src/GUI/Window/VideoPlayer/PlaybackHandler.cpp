#include <cstddef>
#include <format>
#include <glib-object.h>
#include <glib.h>
#include <gst/gstobject.h>
#include <gst/pbutils/gstdiscoverer.h>
#include <memory>
#include <optional>

#include "Globals.hpp"
#include "Logger.hpp"

#include "PlaybackHandler.hpp"

static std::array<std::string, 10> list_YT_urls = {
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

/**
 * @brief Construct a new Playback Handler:: Playback
 * Handler object
 *
 * @param videoArea area where the video will appear
 * @param on_state_changed function to define how it reacts
 * when changed
 */
PlaybackHandler::PlaybackHandler(
    Glib::RefPtr<Gtk::Picture> &videoArea,
    const std::function<void()> &on_state_changed
) {
    _signal_state_changed.connect(on_state_changed);

    GstElement *sink = gst_element_factory_make("gtk4paintablesink", "gtk_sink");

    playbin.reset(gst_element_factory_make("playbin", "player"));

    // setup VideoTime instances for duration and current
    // position
    duration = std::make_unique<VideoTime>(&gst_element_query_duration, playbin.get());
    current  = std::make_unique<VideoTime>(&gst_element_query_position, playbin.get());

    // Set the video sink to the playbin
    g_object_set(playbin.get(), "video-sink", sink, NULL);

    // Setup the paintable from the sink and set it to the
    // videoArea
    GdkPaintable *tmp = nullptr;
    g_object_get(sink, "paintable", &tmp, NULL);
    LOG_ASSERT(tmp);
    paintable.reset(tmp);
    videoArea->set_paintable(Glib::wrap(paintable.get(), true));

    // Bus setup
    GstBus *bus = gst_element_get_bus(playbin.get());
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error", G_CALLBACK(error_cb), this);
    g_signal_connect(G_OBJECT(bus), "message::eos", G_CALLBACK(eos_cb), this);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);
}

/**
 * @brief set the uri to the playback handler
 *
 * @param uri video to set
 * @return true uri was set
 * @return false uri wasn't set
 */
bool
PlaybackHandler::set_uri(std::string uri) {
    GError *err = nullptr;
    duration->invalidate();
    current->invalidate();
    {
        std::shared_ptr<APIClient> api_client = API_CLIENT.lock();
        if (!api_client)
            return false;

        std::optional<std::string> url = uri;
        for (const std::string &yt_url : list_YT_urls)
            if (uri.starts_with(yt_url)) {
                url = api_client->getYtUrl(uri);
                if (!url)
                    return false;
                if (url->empty())
                    return false;
                uri = *url;
                break;
            }
    }

    disc.reset(gst_discoverer_new(5 * GST_SECOND, &err));
    info.reset(gst_discoverer_discover_uri(disc.get(), uri.c_str(), &err));
    sinfo.reset(gst_discoverer_info_get_stream_info(info.get()));
    g_object_set(playbin.get(), "uri", uri.c_str(), NULL);

    // Try to preroll (go to PAUSED state)
    GstStateChangeReturn ret = gst_element_set_state(playbin.get(), GST_STATE_PAUSED);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        LOG_ERROR("Failed to set pipeline to PAUSED for URI {}", uri);
        return false;
    }

    // Wait up to 1 second for async completion
    GstState state2  = GST_STATE_NULL;
    GstState pending = GST_STATE_NULL;
    ret              = gst_element_get_state(playbin.get(), &state2, &pending, GST_SECOND);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        LOG_ERROR("GStreamer failed to open URI {}", uri);
        return false;
    }

    if (state2 < GST_STATE_READY) {
        LOG_ERROR("URI not accepted (state: {})", gst_element_state_get_name(state2));
        return false;
    }
    return true;
}

/**
 * @brief print the error message of the playbin
 *
 * @param bus affected bus
 * @param msg message to print
 * @param pbh playbackhandler
 */
void
PlaybackHandler::error_cb(GstBus * /*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GError *tmp1 = nullptr;
    gchar *tmp2  = nullptr;
    gst_message_parse_error(msg, &tmp1, &tmp2);

    std::unique_ptr<GError *, decltype(&g_clear_error)> err(&tmp1, &g_clear_error);
    std::unique_ptr<gchar, decltype(&g_free)> debug_info(tmp2, &g_free);

    LOG_ERROR(
        "Playback error:\n"
        "\t- source :{}\n"
        "\t- message: {}\n",
        GST_OBJECT_NAME(msg->src),
        *err ? (*err)->message : "unknown"
    );

    LOG_PRINT("\t- debug info:\n");
    std::vector<std::string> lines;
    std::istringstream stream(debug_info ? debug_info.get() : "none");
    for (std::string line; std::getline(stream, line, '\n');)
        lines.push_back(line);

    for (const std::string &line : lines)
        LOG_PRINT("\t\t{}\n", line);

    /* set pipeline to READY so elements can report and
     * cleanup */
    gst_element_set_state(pbh->playbin.get(), GST_STATE_READY);
}

/**
 * @brief apply end of stream status to the playback handler
 *
 * @param bus affected bus
 * @param msg error message
 * @param pbh playback handler
 */
void
PlaybackHandler::eos_cb(GstBus * /*bus*/, GstMessage * /*msg*/, PlaybackHandler *pbh) {
    LOG_INFO("End-Of-Stream reached.");
    if (GST_IS_DISCOVERER_VIDEO_INFO(pbh->get_stream_info()) &&
        gst_discoverer_info_get_duration(pbh->get_info()) == 0) {
        pbh->seek(static_cast<gint64>(0));
        gst_element_set_state(pbh->playbin.get(), GST_STATE_PLAYING);
        return;
    }
    if (pbh->loop) {
        pbh->seek(static_cast<gint64>(0));
        gst_element_set_state(pbh->playbin.get(), GST_STATE_PLAYING);
        return;
    }
    pbh->state_stop();
}

/**
 * @brief change the state of the playback handler
 *
 * @param bus affected bus
 * @param msg error message
 * @param pbh playback handler
 */
void
PlaybackHandler::state_changed_cb(GstBus * /*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GstState old_state;
    GstState new_state;
    GstState pending_state;
    gst_message_parse_state_changed(msg, &old_state, &new_state, &pending_state);
    if (GST_MESSAGE_SRC(msg) == GST_OBJECT(pbh->playbin.get())) {
        pbh->state = new_state;
        LOG_INFO(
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
