#include <gtk/gtk.h>
#include <gst/gst.h>

static GstElement *playbin = NULL;
static GstElement *sink = NULL;
static GdkPaintable *paintable = NULL;

static void
activate (GtkApplication *app, gpointer /*user_data*/) {
  // If plugin is not automatically registered, register it
  // gst_plugin_gtk4_register ();

    // Create main window associated with the GtkApplication so the app
    // stays alive while the window exists
    GtkWindow *window = GTK_WINDOW (gtk_application_window_new (app));
    gtk_window_set_default_size (window, 800, 600);

  // A container, e.g. GtkBox or GtkGrid etc
  GtkWidget *box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_window_set_child (window, box);

  // Create sink element
  sink = gst_element_factory_make ("gtk4paintablesink", "gtk_sink");
  g_assert (sink);

  // Create playbin (or pipeline)
  playbin = gst_element_factory_make ("playbin", "player");
  g_assert (playbin);

  // Set the video-sink property
  g_object_set (playbin, "video-sink", sink, NULL);

  // (Optionally set URI, audio sink, etc)
  g_object_set (playbin, "uri", "file:///home/electronicv/Videos/Shrek.avi", NULL);

  // Add playbin to pipeline (for simple use, playbin is standalone)
  // Or if building own pipeline, add and link

  // Get the paintable
  g_object_get (sink, "paintable", &paintable, NULL);
  g_assert (paintable);

  // Create a GtkPicture to show the paintable
  GtkWidget *picture = gtk_picture_new_for_paintable (paintable);
  gtk_widget_set_hexpand (picture, TRUE);
  gtk_widget_set_vexpand (picture, TRUE);
  gtk_box_append(GTK_BOX (box), picture);

  // Show window
  gtk_window_present (window);

  // Start playing
  gst_element_set_state (playbin, GST_STATE_PLAYING);

    // The window is associated with the GtkApplication; no extra destroy
    // handler is required. The application will keep running while this
    // window exists.
}


int
main (int argc, char **argv) {
    gst_init (&argc, &argv);
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.example.MyApp", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    // Cleanup - only if objects were created
    if (playbin) {
        gst_element_set_state (playbin, GST_STATE_NULL);
        gst_object_unref (playbin);
    }
    // Don't unref sink - playbin owns it after g_object_set
    if (paintable) {
        g_object_unref (paintable);
    }

    return status;
}
