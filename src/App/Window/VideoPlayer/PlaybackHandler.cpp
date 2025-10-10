#include "PlaybackHandler.hpp"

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
    g_object_set(playbin, "uri", uri.c_str(), NULL);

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
    g_printerr("Error received from element %s: %s\n",
        GST_OBJECT_NAME(msg->src),
        err ? err->message : "unknown"
    );
    g_printerr("Debugging information: %s\n",
        debug_info ? debug_info : "none"
    );
    g_clear_error(&err);
    g_free(debug_info);
    gst_element_set_state(pbh->playbin, GST_STATE_READY);
}

void PlaybackHandler::eos_cb(GstBus */*bus*/, GstMessage *, PlaybackHandler *pbh) {
    g_print("End-Of-Stream reached.\n");
    gst_element_set_state(pbh->playbin, GST_STATE_READY);
}

void PlaybackHandler::state_changed_cb(GstBus */*bus*/, GstMessage *msg, PlaybackHandler *pbh) {
    GstState old_state, new_state, pending_state;
    gst_message_parse_state_changed(
        msg,
        &old_state,
        &new_state,
        &pending_state);
    if (GST_MESSAGE_SRC(msg) == GST_OBJECT(pbh->playbin)) {
        pbh->state = new_state;
        g_print("Change state from %s set to %s\n",
            gst_element_state_get_name(old_state),
            gst_element_state_get_name(new_state)
        );
        if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
            pbh->_signal_state_changed.emit();
    }
}
