#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/button.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "App.hpp"

void App::on_activate() {
    Glib::RefPtr<Gtk::Builder> builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Main window setup
    Glib::RefPtr<Gtk::ApplicationWindow> window = builder->get_object<Gtk::ApplicationWindow>("main_window");
    g_assert(window);
    add_window(*window);
        window->signal_close_request().connect(
        [this]() {
            _player.reset();
            quit();
            return false;
        },
        false
    );

    // Video player setup AFTER window to ensure proper GDK context
    _player = std::make_unique<VideoPlayer>(builder);

    // Connect button signals
    Glib::RefPtr<Gtk::Button> button_play = builder->get_object<Gtk::Button>("play_button");
    g_assert(button_play);
    button_play->signal_clicked().connect([this]() { _player->play(); });

    Glib::RefPtr<Gtk::Button> button_pause = builder->get_object<Gtk::Button>("pause_button");
    g_assert(button_pause);
    button_pause->signal_clicked().connect([this]() { _player->pause(); });

    Glib::RefPtr<Gtk::Button> button_stop = builder->get_object<Gtk::Button>("stop_button");
    g_assert(button_stop);
    button_stop->signal_clicked().connect([this]() { _player->stop(); });

    // Run
    window->show();
    _player->play();
}
