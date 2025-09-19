#include <cstring>
#include <gtkmm.h>
#include <gst/gst.h>

typedef struct _CustomData {
  GstElement *playbin;
  GtkWidget *sink_widget_raw; // raw widget coming from gst gtk sink
  Gtk::Widget *sink_widget;   // wrapped gtkmm widget (may be nullptr if wrapping fails)
  Gtk::Scale *slider;
  Gtk::TextView *streams_list;
  sigc::connection slider_conn;
  GstState state;
  gint64 duration;
} CustomData;

static void play_cb(CustomData *data) {
  gst_element_set_state(data->playbin, GST_STATE_PLAYING);
}

static void pause_cb(CustomData *data) {
  gst_element_set_state(data->playbin, GST_STATE_PAUSED);
}

static void stop_cb(CustomData *data) {
  gst_element_set_state(data->playbin, GST_STATE_READY);
}

static gboolean refresh_ui_cpp(CustomData *data) {
  gint64 current = -1;

  if (data->state < GST_STATE_PAUSED)
    return TRUE;

  if (!GST_CLOCK_TIME_IS_VALID(data->duration)) {
    if (!gst_element_query_duration(data->playbin, GST_FORMAT_TIME, &data->duration)) {
      g_printerr("Could not query current duration.\n");
    } else {
      if (data->slider)
        data->slider->set_range(0, (gdouble)data->duration / GST_SECOND);
    }
  }

  if (gst_element_query_position(data->playbin, GST_FORMAT_TIME, &current)) {
    if (data->slider && data->slider_conn.connected()) {
      data->slider_conn.block();
      data->slider->set_value((gdouble)current / GST_SECOND);
      data->slider_conn.unblock();
    }
  }
  return TRUE;
}

static void slider_cb_cpp(CustomData *data) {
  if (!data->slider) return;
  gdouble value = data->slider->get_value();
  gst_element_seek_simple(
    data->playbin,
    GST_FORMAT_TIME,
    (GstSeekFlags)(GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT),
    (gint64)(value * GST_SECOND)
  );
}

static void error_cb(GstBus * /*bus*/, GstMessage *msg, CustomData *data) {
  GError *err;
  gchar *debug_info;

  gst_message_parse_error(msg, &err, &debug_info);
  g_printerr("Error received from element %s: %s\n", GST_OBJECT_NAME(msg->src), err->message);
  g_printerr("Debugging information: %s\n", debug_info ? debug_info : "none");
  g_clear_error(&err);
  g_free(debug_info);

  gst_element_set_state(data->playbin, GST_STATE_READY);
}

static void eos_cb(GstBus * /*bus*/, GstMessage * /*msg*/, CustomData *data) {
  g_print("End-Of-Stream reached.\n");
  gst_element_set_state(data->playbin, GST_STATE_READY);
}

static void state_changed_cb(GstBus * /*bus*/, GstMessage *msg, CustomData *data) {
  GstState old_state, new_state, pending_state;
  gst_message_parse_state_changed(msg, &old_state, &new_state, &pending_state);
  if (GST_MESSAGE_SRC(msg) == GST_OBJECT(data->playbin)) {
    data->state = new_state;
    g_print("State set to %s\n", gst_element_state_get_name(new_state));
    if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED) {
      refresh_ui_cpp(data);
    }
  }
}

int main(int argc, char *argv[]) {
  GstStateChangeReturn ret;
  GstBus *bus;
  GstElement *gtkglsink = nullptr;
  GstElement *videosink = nullptr;

  gst_init(&argc, &argv);
  auto app = Gtk::Application::create(argc, argv, "org.example.gstgtkmm");

  CustomData data;
  std::memset((void*)&data, 0, sizeof(data));
  data.duration = GST_CLOCK_TIME_NONE;

  data.playbin = gst_element_factory_make("playbin", "playbin");
  videosink = gst_element_factory_make("glsinkbin", "glsinkbin");
  gtkglsink = gst_element_factory_make("gtkglsink", "gtkglsink");

  if (gtkglsink != nullptr && videosink != nullptr) {
    g_printerr("Successfully created GTK GL Sink\n");
    g_object_set(videosink, "sink", gtkglsink, NULL);
    g_object_get(gtkglsink, "widget", &data.sink_widget_raw, NULL);
  } else {
    g_printerr("Could not create gtkglsink, falling back to gtksink.\n");
    videosink = gst_element_factory_make("gtksink", "gtksink");
    g_object_get(videosink, "widget", &data.sink_widget_raw, NULL);
  }

  if (!data.playbin || !videosink) {
    g_printerr("Not all elements could be created.\n");
    return -1;
  }

  g_object_set(data.playbin, "uri", "https://gstreamer.freedesktop.org/data/media/sintel_trailer-480p.webm", NULL);
  g_object_set(data.playbin, "video-sink", videosink, NULL);

  // Build GTKMM UI
  Gtk::Window window;
  window.set_default_size(640, 480);

  // Stop pipeline and quit when window is closed
  window.signal_hide().connect([&data, &app]() {
    stop_cb(&data);
    app->quit();
  });

  // Controls
  Gtk::Box *controls = Gtk::manage(new Gtk::Box(Gtk::ORIENTATION_HORIZONTAL, 2));
  Gtk::Button *play_button = Gtk::manage(new Gtk::Button("Play"));
  play_button->signal_clicked().connect([&data]() { play_cb(&data); });
  Gtk::Button *pause_button = Gtk::manage(new Gtk::Button("Pause"));
  pause_button->signal_clicked().connect([&data]() { pause_cb(&data); });
  Gtk::Button *stop_button = Gtk::manage(new Gtk::Button("Stop"));
  stop_button->signal_clicked().connect([&data]() { stop_cb(&data); });

  // Slider
  data.slider = Gtk::manage(new Gtk::Scale(Gtk::ORIENTATION_HORIZONTAL));
  data.slider->set_range(0, 100);
  data.slider->set_draw_value(false);
  data.slider->set_digits(0);
  // connect slider with a sigc connection so we can block/unblock it
  data.slider_conn = data.slider->signal_value_changed().connect([&data]() { slider_cb_cpp(&data); });

  controls->pack_start(*play_button, Gtk::PACK_SHRINK);
  controls->pack_start(*pause_button, Gtk::PACK_SHRINK);
  controls->pack_start(*stop_button, Gtk::PACK_SHRINK);
  controls->pack_start(*data.slider, Gtk::PACK_EXPAND_WIDGET);

  // Streams list (text view)
  data.streams_list = Gtk::manage(new Gtk::TextView());
  data.streams_list->set_editable(false);

  // Main horizontal box: video + streams
  auto main_hbox = Gtk::manage(new Gtk::Box(Gtk::ORIENTATION_HORIZONTAL, 2));

  // Wrap raw GtkWidget from gstreamer into a gtkmm widget if possible
  data.sink_widget = nullptr;
  if (data.sink_widget_raw) {
    try {
      Gtk::Widget *wrapped = Glib::wrap(GTK_WIDGET(data.sink_widget_raw));
      data.sink_widget = wrapped;
      main_hbox->pack_start(*data.sink_widget, Gtk::PACK_EXPAND_WIDGET);
    } catch (...) {
      // Fallback: create a placeholder
      auto placeholder = Gtk::manage(new Gtk::Label("Video sink widget unavailable"));
      main_hbox->pack_start(*placeholder, Gtk::PACK_EXPAND_WIDGET);
    }
  } else {
    auto placeholder = Gtk::manage(new Gtk::Label("Video sink widget unavailable"));
    main_hbox->pack_start(*placeholder, Gtk::PACK_EXPAND_WIDGET);
  }

  main_hbox->pack_start(*data.streams_list, Gtk::PACK_SHRINK);

  // Vertical main box
  auto main_box = Gtk::manage(new Gtk::Box(Gtk::ORIENTATION_VERTICAL, 2));
  main_box->pack_start(*main_hbox, Gtk::PACK_EXPAND_WIDGET);
  main_box->pack_start(*controls, Gtk::PACK_SHRINK);

  window.add(*main_box);
  window.show_all();

  // Bus setup
  bus = gst_element_get_bus(data.playbin);
  gst_bus_add_signal_watch(bus);
  g_signal_connect(G_OBJECT(bus), "message::error", (GCallback)error_cb, &data);
  g_signal_connect(G_OBJECT(bus), "message::eos", (GCallback)eos_cb, &data);
  g_signal_connect(G_OBJECT(bus), "message::state-changed", (GCallback)state_changed_cb, &data);
  gst_object_unref(bus);

  // Start playing
  ret = gst_element_set_state(data.playbin, GST_STATE_PLAYING);
  if (ret == GST_STATE_CHANGE_FAILURE) {
    g_printerr("Unable to set the pipeline to the playing state.\n");
    gst_object_unref(data.playbin);
    gst_object_unref(videosink);
    return -1;
  }

  // Periodic UI refresh (1s)
  Glib::signal_timeout().connect([&data]() -> bool { return refresh_ui_cpp(&data); }, 1000);

  // Run GTK main loop
  app->run(window);

  // Cleanup
  gst_element_set_state(data.playbin, GST_STATE_NULL);
  gst_object_unref(data.playbin);
  gst_object_unref(videosink);

  return 0;
}
