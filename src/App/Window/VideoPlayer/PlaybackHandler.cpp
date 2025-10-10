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

    // Set the URI to play
    g_object_set(playbin, "uri", "file:///home/electronicv/Videos/Hibikase.mp4", NULL);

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
