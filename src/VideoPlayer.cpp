#include <iostream>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop

#include "VideoPlayer.hpp"


VideoPlayer::VideoPlayer(Glib::RefPtr<Gtk::Picture> picture, Glib::RefPtr<Gtk::Scale> slider)
    : _picture(picture), _slider(slider) {
    sink = gst_element_factory_make("gtk4paintablesink", "gtk_sink");
    g_assert(sink);

    playbin = gst_element_factory_make("playbin", "player");
    g_assert(playbin);

    g_object_set(playbin, "video-sink", sink, NULL);
    g_object_set(playbin, "uri", "file:///home/electronicv/Videos/Bad_apple.mp4", NULL);

    g_object_get(sink, "paintable", &paintable, NULL);
    g_assert(paintable);

    // Attach paintable to GtkPicture loaded from UI
    _picture->set_paintable(Glib::wrap(paintable, true));

    // Connect slider signal
    slider_conn = _slider->signal_value_changed().connect(
        [this]() { this->seek(); },
        false
    );

    // Periodic UI refresh;
    ui_refresh_conn = Glib::signal_timeout().connect(
        [this]() { return refresh_ui(); },
        1000
    );

    // Bus setup
    bus = gst_element_get_bus(playbin);
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb),         this);
    g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb),           this);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);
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
    // Note: sink is unreffed by playbin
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
        _slider->set_range(0, static_cast<gdouble>(duration) / GST_SECOND);
    }
    if (gst_element_query_position(playbin, GST_FORMAT_TIME, &current)) {
        if (slider_conn.connected()) {
            slider_conn.block();
            _slider->set_value(static_cast<gdouble>(current) / GST_SECOND);
            slider_conn.unblock();
        } else
            std::cerr << "slider connection not established" << std::endl;
    } else
        std::cerr << "could not query current position" << std::endl;

    return true;
}

void VideoPlayer::seek() {
    if (!_slider)
        return;
    const gdouble value = _slider->get_value();
    std::cerr << "Seeking to " << value << " seconds" << std::endl;
    gst_element_seek_simple(
        playbin,
        GST_FORMAT_TIME,
        static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH), // add GST_SEEK_FLAG_KEY_UNIT to seek to keyframes only
        static_cast<gint64>(value * GST_SECOND)
    );
}
