#include <string>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
public:
    VideoPlayer() {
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
        GstBus *bus = gst_element_get_bus(playbin);
        gst_bus_add_signal_watch(bus);
        g_signal_connect(G_OBJECT(bus), "message::error",         G_CALLBACK(error_cb),         this);
        g_signal_connect(G_OBJECT(bus), "message::eos",           G_CALLBACK(eos_cb),           this);
        g_signal_connect(G_OBJECT(bus), "message::state-changed", G_CALLBACK(state_changed_cb), this);
        gst_object_unref(bus);
    }

    ~VideoPlayer() {
        if (playbin) gst_object_unref(playbin);
        if (videosink) gst_object_unref(videosink);
    }

    void play() {
        gst_element_set_state(playbin, GST_STATE_PLAYING);
    }
    void pause() {
        gst_element_set_state(playbin, GST_STATE_PAUSED);
    }
    void stop() {
        gst_element_set_state(playbin, GST_STATE_READY);
    }

    void set_slider(Gtk::Scale *s) {
        slider = s;
    }
    void set_streams_list(Gtk::TextView *tv) {
        streams_list = tv;
    }
    GtkWidget *get_sink_widget_raw() {
        return sink_widget_raw;
    }

    bool refresh_ui() {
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

    void seek() {
        if (!slider) return;
        const gdouble value = slider->get_value();
        gst_element_seek_simple(playbin, GST_FORMAT_TIME,
            static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
            static_cast<gint64>(value * GST_SECOND));
    }

    void connect_slider() {
        if (slider) slider_conn = slider->signal_value_changed().connect(sigc::mem_fun(*this, &VideoPlayer::seek));
    }

    bool start() {
        if (gst_element_set_state(playbin, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE) {
            g_printerr("Unable to set the pipeline to the playing state.\n");
            return false;
        }
        return true;
    }

private:
    GstElement *     playbin = nullptr;
    GstElement *     videosink = nullptr;
    GtkWidget *      sink_widget_raw = nullptr;
    Gtk::Scale *     slider = nullptr;
    Gtk::TextView *  streams_list = nullptr;
    sigc::connection slider_conn;
    GstState         state = GST_STATE_NULL;
    gint64           duration = GST_CLOCK_TIME_NONE;

    // callback for error messages
    static void error_cb(GstBus *, GstMessage *msg, VideoPlayer *vp) {
        GError *err = nullptr;
        gchar *debug_info = nullptr;
        gst_message_parse_error(msg, &err, &debug_info);
        g_printerr("Error received from element %s: %s\n",
            GST_OBJECT_NAME(msg->src),
            err ? err->message : "unknown");
        g_printerr("Debugging information: %s\n",
            debug_info ? debug_info : "none");
        g_clear_error(&err);
        g_free(debug_info);
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for end-of-stream messages
    static void eos_cb(GstBus *, GstMessage *, VideoPlayer *vp) {
        g_print("End-Of-Stream reached.\n");
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for state-changed messages
    static void state_changed_cb(GstBus *, GstMessage *msg, VideoPlayer *vp) {
        GstState old_state, new_state, pending_state;
        gst_message_parse_state_changed(
            msg,
            &old_state,
            &new_state,
            &pending_state);
        if (GST_MESSAGE_SRC(msg) == GST_OBJECT(vp->playbin)) {
            vp->state = new_state;
            g_print("State set to %s\n", gst_element_state_get_name(new_state));
            if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
                vp->refresh_ui();
        }
    }
};

class MainWindow {
public:
    MainWindow(VideoPlayer &vp):
        video_player(vp) {
        window.set_default_size(640, 480);
        window.signal_hide().connect(sigc::mem_fun(*this, &MainWindow::on_hide));

        // Controls
        play_button.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_play));
        pause_button.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_pause));
        stop_button.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_stop));

        slider.set_range(0, 100);
        slider.set_draw_value(false);
        slider.set_digits(0);
        video_player.set_slider(&slider);
        video_player.connect_slider();

        streams_list.set_editable(false);
        video_player.set_streams_list(&streams_list);

        controls.pack_start(play_button, Gtk::PACK_SHRINK);
        controls.pack_start(pause_button, Gtk::PACK_SHRINK);
        controls.pack_start(stop_button, Gtk::PACK_SHRINK);
        controls.pack_start(slider, Gtk::PACK_EXPAND_WIDGET);

        // Video sink
        if (video_player.get_sink_widget_raw()) {
            try {
                Gtk::Widget *wrapped = Glib::wrap(GTK_WIDGET(video_player.get_sink_widget_raw()));
                main_hbox.pack_start(*wrapped, Gtk::PACK_EXPAND_WIDGET);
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
        main_box.pack_start(controls, Gtk::PACK_SHRINK);
        window.add(main_box);
        window.show_all();
    }

    ~MainWindow() {}

    void run(Glib::RefPtr<Gtk::Application> app) {
        app->run(window);
    }

private:
    VideoPlayer &video_player;
    Gtk::Window window;
    Gtk::Box main_box{Gtk::ORIENTATION_VERTICAL, 2};
    Gtk::Box main_hbox{Gtk::ORIENTATION_HORIZONTAL, 2};
    Gtk::Box controls{Gtk::ORIENTATION_HORIZONTAL, 2};
    Gtk::Button play_button{"Play"};
    Gtk::Button pause_button{"Pause"};
    Gtk::Button stop_button{"Stop"};
    Gtk::Scale slider{Gtk::ORIENTATION_HORIZONTAL};
    Gtk::TextView streams_list;

    void on_play() { video_player.play(); }
    void on_pause() { video_player.pause(); }
    void on_stop() { video_player.stop(); }
    void on_hide() { video_player.stop(); }
};

int main(int argc, char *argv[]) {
    gst_init(&argc, &argv);
    Glib::RefPtr<Gtk::Application> app = Gtk::Application::create(argc, argv, "org.example.gstgtkmm");

    try {
        VideoPlayer video_player;
        MainWindow main_window(video_player);

        if (!video_player.start()) return -1;

        // Periodic UI refresh
        Glib::signal_timeout().connect(sigc::mem_fun(video_player, &VideoPlayer::refresh_ui), 1000);

        main_window.run(app);

        // Cleanup handled in destructors
    } catch (const std::exception &e) {
        g_printerr("Error: %s\n", e.what());
        return -1;
    }

    return 0;
}
