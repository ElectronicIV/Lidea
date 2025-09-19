#include "VideoPlayer.hpp"

VideoPlayer::VideoPlayer() {
    // Create GStreamer elements
    playbin   = gst_element_factory_make("playbin",   "playbin");
    videosink = gst_element_factory_make("glsinkbin", "glsinkbin");
    GstElement *gtkglsink = gst_element_factory_make("gtkglsink", "gtkglsink");

    // Set up video sink
    if (gtkglsink && videosink) {
        g_printerr("Successfully created GTK GL Sink\n");
        g_object_set(videosink, "sink", gtkglsink, nullptr);
        g_object_get(gtkglsink, "widget", &sink_widget_raw, nullptr);
    } else {
        g_printerr("Could not create gtkglsink, falling back to gtksink.\n");
        gst_object_unref(videosink);
        videosink = gst_element_factory_make("gtksink", "gtksink");
        g_object_get(videosink, "widget", &sink_widget_raw, nullptr);
    }

    if (!playbin || !videosink) {
        g_printerr("Not all GStreamer elements could be created.\n");
        throw std::runtime_error("Failed to create GStreamer elements");
    }

    // Set the URI to play
    const std::string uri = "https://gstreamer.freedesktop.org/data/media/sintel_trailer-480p.webm";
    g_object_set(playbin, "uri", uri.c_str(), nullptr);
    g_object_set(playbin, "video-sink", videosink, nullptr);

    // Bus setup
    bus = gst_element_get_bus(playbin);
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb),         this);
    g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb),           this);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);
}

VideoPlayer::~VideoPlayer() {
    // Ensure pipeline and internal elements are transitioned to NULL so they can clean up
    if (playbin)
        gst_element_set_state(playbin, GST_STATE_NULL);

    // Disconnect slider callback
    if (slider_conn.connected())
        slider_conn.disconnect();

    // Remove bus signal watch and unref bus
    if (bus) {
        gst_bus_remove_signal_watch(bus);
        gst_object_unref(bus);
    }

    // Unref sink widget if obtained
    if (sink_widget_raw)
        g_object_unref(sink_widget_raw);

    // Unref GStreamer elements
    if (playbin)
        gst_object_unref(playbin);
    if (videosink)
        gst_object_unref(videosink);
}

bool VideoPlayer::refresh_ui() {
    gint64 current = -1;
    if (state < GST_STATE_PAUSED) return true;
    if (!GST_CLOCK_TIME_IS_VALID(duration)) {
        if (!gst_element_query_duration(playbin, GST_FORMAT_TIME, &duration))
            g_printerr("Could not query current duration.\n");
        else if (slider)
            slider->set_range(0, static_cast<gdouble>(duration) / GST_SECOND);
    }
    if (gst_element_query_position(playbin, GST_FORMAT_TIME, &current))
        if (slider && slider_conn.connected()) {
            slider_conn.block();
            slider->set_value(static_cast<gdouble>(current) / GST_SECOND);
            slider_conn.unblock();
        }
    return true;
}

void VideoPlayer::seek() {
    if (!slider) return;
    const gdouble value = slider->get_value();
    gst_element_seek_simple(playbin, GST_FORMAT_TIME,
        static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
        static_cast<gint64>(value * GST_SECOND));
}

void VideoPlayer::connect_slider() {
    if (slider)
        slider_conn = slider->signal_value_changed().connect(sigc::mem_fun(*this, &VideoPlayer::seek));
}

bool VideoPlayer::start() {
    if (gst_element_set_state(playbin, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE) {
        g_printerr("Unable to set the pipeline to the playing state.\n");
        return false;
    }
    return true;
}
