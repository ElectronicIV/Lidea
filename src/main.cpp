#include <string>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

struct CustomData {
    GstElement *     playbin         = nullptr;
    GstElement *     videosink       = nullptr;
    GtkWidget *      sink_widget_raw = nullptr; // raw widget from GStreamer sink
    Gtk::Widget *    sink_widget     = nullptr;   // wrapped gtkmm widget (non-owning)
    Gtk::Scale *     slider          = nullptr;         // non-owning pointer to slider widget
    Gtk::TextView *  streams_list    = nullptr;
    sigc::connection slider_conn;
    GstState         state           =  GST_STATE_NULL;
    gint64           duration        = GST_CLOCK_TIME_NONE;
};

static void play_cb(CustomData *d) {
    gst_element_set_state(d->playbin, GST_STATE_PLAYING);
}
static void pause_cb(CustomData *d) {
    gst_element_set_state(d->playbin, GST_STATE_PAUSED);
}
static void stop_cb(CustomData *d) {
    gst_element_set_state(d->playbin, GST_STATE_READY);
}

static bool refresh_ui(CustomData &data)
{
    gint64 current = -1;

    if (data.state < GST_STATE_PAUSED)
        return true;

    if (!GST_CLOCK_TIME_IS_VALID(data.duration)) {
        if (!gst_element_query_duration(data.playbin, GST_FORMAT_TIME, &data.duration))
            g_printerr("Could not query current duration.\n");
        else if (data.slider)
            data.slider->set_range(
                0,
                static_cast<gdouble>(data.duration) / GST_SECOND);
    }

    // Query the current position of the stream
    if (gst_element_query_position(data.playbin, GST_FORMAT_TIME, &current))
        if (data.slider && data.slider_conn.connected()) {
            data.slider_conn.block();
            data.slider->set_value(static_cast<gdouble>(current) / GST_SECOND);
            data.slider_conn.unblock();
        }

    return true; // keep timeout
}

static void slider_seek(CustomData *data)
{
    if (!data->slider) return;
    const gdouble value = data->slider->get_value();
    gst_element_seek_simple(
        data->playbin,
        GST_FORMAT_TIME,
        static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
        static_cast<gint64>(value * GST_SECOND)
    );
}

static void error_cb(GstBus * /*bus*/, GstMessage *msg, CustomData *data)
{
    GError *err = nullptr;
    gchar *debug_info = nullptr;
    gst_message_parse_error(msg, &err, &debug_info);
    g_printerr("Error received from element %s: %s\n", GST_OBJECT_NAME(msg->src), err ? err->message : "unknown");
    g_printerr("Debugging information: %s\n", debug_info ? debug_info : "none");
    g_clear_error(&err);
    g_free(debug_info);

    gst_element_set_state(data->playbin, GST_STATE_READY);
}

static void eos_cb(GstBus * /*bus*/, GstMessage * /*msg*/, CustomData *data)
{
    g_print("End-Of-Stream reached.\n");
    gst_element_set_state(data->playbin, GST_STATE_READY);
}

static void state_changed_cb(GstBus * /*bus*/, GstMessage *msg, CustomData *data)
{
    GstState old_state, new_state, pending_state;
    gst_message_parse_state_changed(msg, &old_state, &new_state, &pending_state);
    if (GST_MESSAGE_SRC(msg) == GST_OBJECT(data->playbin)) {
        data->state = new_state;
        g_print("State set to %s\n", gst_element_state_get_name(new_state));
        if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED) {
            refresh_ui(*data);
        }
    }
}

int main(int argc, char *argv[])
{
    gst_init(&argc, &argv);
    auto app = Gtk::Application::create(argc, argv, "org.example.gstgtkmm");

    CustomData data;

    data.playbin          = gst_element_factory_make("playbin",   "playbin");
    data.videosink        = gst_element_factory_make("glsinkbin", "glsinkbin");
    GstElement *gtkglsink = gst_element_factory_make("gtkglsink", "gtkglsink");

    if (gtkglsink && data.videosink) {
        g_printerr("Successfully created GTK GL Sink\n");
        g_object_set(data.videosink, "sink",   gtkglsink,             nullptr);
        g_object_get(gtkglsink,      "widget", &data.sink_widget_raw, nullptr);
    } else {
        g_printerr("Could not create gtkglsink, falling back to gtksink.\n");
        gst_object_unref(data.videosink);
        data.videosink = gst_element_factory_make("gtksink", "gtksink");
        g_object_get(data.videosink, "widget", &data.sink_widget_raw, nullptr);
    }

    if (!data.playbin || !data.videosink) {
        g_printerr("Not all GStreamer elements could be created.\n");
        return -1;
    }

    const std::string uri = "https://gstreamer.freedesktop.org/data/media/sintel_trailer-480p.webm";
    g_object_set(data.playbin, "uri", uri.c_str(), nullptr);
    g_object_set(data.playbin, "video-sink", data.videosink, nullptr);

    // Build GTKmm UI (use stack objects where possible)
    Gtk::Window window;
    window.set_default_size(640, 480);
    window.signal_hide().connect([&data, &app]() {
        stop_cb(&data);
        app->quit();
    });

    // Controls
    Gtk::Box main_box( Gtk::ORIENTATION_VERTICAL,   2);
    Gtk::Box main_hbox(Gtk::ORIENTATION_HORIZONTAL, 2);
    Gtk::Box controls( Gtk::ORIENTATION_HORIZONTAL, 2);

    Gtk::Button play_button("Play");
    play_button.signal_clicked().connect( [&data]() { play_cb(&data); });
    Gtk::Button pause_button("Pause");
    pause_button.signal_clicked().connect([&data]() { pause_cb(&data); });
    Gtk::Button stop_button("Stop");
    stop_button.signal_clicked().connect( [&data]() { stop_cb(&data); });

    Gtk::Scale slider(Gtk::ORIENTATION_HORIZONTAL);
    slider.set_range(0, 100);
    slider.set_draw_value(false);
    slider.set_digits(0);
    data.slider = &slider;
    // connect slider so we can block/unblock it in refresh_ui
    data.slider_conn = slider.signal_value_changed().connect([&data]() { slider_seek(&data); });

    controls.pack_start(play_button,  Gtk::PACK_SHRINK);
    controls.pack_start(pause_button, Gtk::PACK_SHRINK);
    controls.pack_start(stop_button,  Gtk::PACK_SHRINK);
    controls.pack_start(slider,       Gtk::PACK_EXPAND_WIDGET);

    Gtk::TextView streams_list;
    streams_list.set_editable(false);
    data.streams_list = &streams_list;

    // Wrap GStreamer-provided GtkWidget into gtkmm widget if possible
    if (data.sink_widget_raw) {
        try {
            Gtk::Widget *wrapped = Glib::wrap(GTK_WIDGET(data.sink_widget_raw));
            data.sink_widget = wrapped;
            main_hbox.pack_start(*data.sink_widget, Gtk::PACK_EXPAND_WIDGET);
        } catch (...) {
            Gtk::Label placeholder("Video sink widget unavailable");
            main_hbox.pack_start(placeholder, Gtk::PACK_EXPAND_WIDGET);
        }
    } else {
        Gtk::Label placeholder("Video sink widget unavailable");
        main_hbox.pack_start(placeholder, Gtk::PACK_EXPAND_WIDGET);
    }

    main_hbox.pack_start(streams_list, Gtk::PACK_SHRINK);

    main_box.pack_start(main_hbox, Gtk::PACK_EXPAND_WIDGET);
    main_box.pack_start(controls,  Gtk::PACK_SHRINK);

    window.add(main_box);
    window.show_all();

    // Bus setup (still using C API)
    GstBus *bus = gst_element_get_bus(data.playbin);
    gst_bus_add_signal_watch(bus);
    g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb), &data);
    g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb), &data);
    g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), &data);
    gst_object_unref(bus);

    // Start playing
    if (gst_element_set_state(data.playbin, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE) {
        g_printerr("Unable to set the pipeline to the playing state.\n");
        gst_object_unref(data.playbin);
        gst_object_unref(data.videosink);
        return -1;
    }

    // Periodic UI refresh (1s)
    Glib::signal_timeout().connect([&data]() -> bool { return refresh_ui(data); }, 1000);

    app->run(window);

    // Cleanup
    gst_element_set_state(data.playbin, GST_STATE_NULL);
    gst_object_unref(data.playbin);
    gst_object_unref(data.videosink);

    return 0;
}
