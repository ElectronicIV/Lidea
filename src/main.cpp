#include "MainWindow.hpp"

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
