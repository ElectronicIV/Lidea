#include "MainWindow.hpp"

int main(int argc, char *argv[]) {
    gst_init(&argc, &argv);
    Glib::RefPtr<Gtk::Application> app = Gtk::Application::create(
        argc,
        argv,
        "org.example.gstgtkmm");

    try {
        MainWindow main_window;

        main_window.run(app);
    } catch (const std::exception &e) {
        g_printerr("Error: %s\n", e.what());
        return 84;
    }

    return 0;
}
