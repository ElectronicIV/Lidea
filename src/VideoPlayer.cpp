#include <iostream>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop

#include "VideoPlayer.hpp"


VideoPlayer::VideoPlayer(Glib::RefPtr<Gtk::Builder> builder) {
    // UI elements from builder
    slider = builder->get_object<Gtk::Scale>("video_slider");
    g_assert(slider);
    slider_conn = slider->signal_value_changed().connect(
        [this]() { seek(); },
        false
    );

    toggle_playback = builder->get_object<Gtk::Button>("button_toggle_playback");
    g_assert(toggle_playback);

    picture = builder->get_object<Gtk::Picture>("video_area");
    g_assert(picture);

    // GStreamer setup
    GstElement *sink = gst_element_factory_make("gtk4paintablesink", "gtk_sink");
    g_assert(sink);
    playbin = gst_element_factory_make("playbin", "player");
    g_assert(playbin);
    g_object_set(playbin, "video-sink", sink, NULL);

    // Set the URI to play
    g_object_set(playbin, "uri", "file:///home/lilianbazantay/Videos/Webcam/2023-12-08-100358.webm", NULL);

    // Get the paintable from the sink and set it to the picture
    g_object_get(sink, "paintable", &paintable, NULL);
    g_assert(paintable);
    picture->set_paintable(Glib::wrap(paintable, true));

    // Bus setup
    bus = gst_element_get_bus(playbin);
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb),         this);
    g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb),           this);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);

    // Periodic UI refresh;
    ui_refresh_conn = Glib::signal_timeout().connect(
        [this]() { return refresh_ui(); },
        1000
    );
}

VideoPlayer::~VideoPlayer() {
    if (playbin) {
        gst_element_set_state(playbin, GST_STATE_NULL);
        gst_object_unref(playbin);
        playbin = nullptr;
    }
    if (paintable) {
        g_object_unref(paintable);
        paintable = nullptr;
    }
    if (ui_refresh_conn.connected())
        ui_refresh_conn.disconnect();
}

bool VideoPlayer::refresh_ui() {
    gint64 current = -1;
    if (state != GST_STATE_PLAYING)
        return true;
    if (!GST_CLOCK_TIME_IS_VALID(duration)) {
        if (!gst_element_query_duration(playbin, GST_FORMAT_TIME, &duration))
            g_printerr("Could not query current duration.\n");
        std::cerr << "Video Duration: " << duration / GST_SECOND << " seconds" << std::endl;
        slider->set_range(0, static_cast<gdouble>(duration) / GST_SECOND);
    }
    if (gst_element_query_position(playbin, GST_FORMAT_TIME, &current)) {
        if (slider_conn.connected()) {
            slider_conn.block();
            slider->set_value(static_cast<gdouble>(current) / GST_SECOND);
            slider_conn.unblock();
        } else
            std::cerr << "slider connection not established" << std::endl;
    } else
        std::cerr << "could not query current position" << std::endl;

    return true;
}

void VideoPlayer::seek() {
    if (!slider)
        return;
    const gdouble value = slider->get_value();
    std::cerr << "Seeking to " << value << " seconds" << std::endl;
    gst_element_seek_simple(
        playbin,
        GST_FORMAT_TIME,
        static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH), // add GST_SEEK_FLAG_KEY_UNIT to seek to keyframes only
        static_cast<gint64>(value * GST_SECOND)
    );
}
