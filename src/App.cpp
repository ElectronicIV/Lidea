#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "App.hpp"
#include "VideoPlayer.hpp"

void App::on_activate() {
    Glib::RefPtr<Gtk::Builder> builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Get the main window
    Glib::RefPtr<Gtk::ApplicationWindow> window = builder->get_object<Gtk::ApplicationWindow>("main_window");
    g_assert(window);
    add_window(*window);

    // Lookup the GtkPicture where the video should be displayed
    Glib::RefPtr<Gtk::Picture> picture = builder->get_object<Gtk::Picture>("video_area");
    g_assert(picture);
    VideoPlayer* player = new VideoPlayer(picture);

    window->signal_close_request().connect([player, this]() {
        delete player;
        this->quit();
        return false;
    }, false);

    // Show window
    window->show();
    player->play();
}
