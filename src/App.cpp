#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/button.h>
#include <gtkmm/builder.h>
#include <gtkmm.h>
#pragma GCC diagnostic pop

#include "App.hpp"
#include "VideoPlayer.hpp"

void App::on_activate() {
    Glib::RefPtr<Gtk::Builder> builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Get the main window
    Glib::RefPtr<Gtk::ApplicationWindow> window = builder->get_object<Gtk::ApplicationWindow>("main_window");
    g_assert(window);
    add_window(*window);

    Glib::RefPtr<Gtk::Scale> slider = builder->get_object<Gtk::Scale>("video_slider");
    g_assert(slider);

    // Lookup the GtkPicture where the video should be displayed
    Glib::RefPtr<Gtk::Picture> picture = builder->get_object<Gtk::Picture>("video_area");
    g_assert(picture);
    VideoPlayer* player = new VideoPlayer(picture, slider);

    window->signal_close_request().connect(
        [player, this]() {
            delete player;
            this->quit();
            return false;
        },
        false
    );

    // Connect button signals
    Glib::RefPtr<Gtk::Button> button_play = builder->get_object<Gtk::Button>("play_button");
    g_assert(button_play);
    button_play->signal_clicked().connect([player]() { player->play(); });

    Glib::RefPtr<Gtk::Button> button_pause = builder->get_object<Gtk::Button>("pause_button");
    g_assert(button_pause);
    button_pause->signal_clicked().connect([player]() { player->pause(); });

    Glib::RefPtr<Gtk::Button> button_stop = builder->get_object<Gtk::Button>("stop_button");
    g_assert(button_stop);
    button_stop->signal_clicked().connect([player]() { player->stop(); });

    // Show window
    window->show();
    player->play();
}
