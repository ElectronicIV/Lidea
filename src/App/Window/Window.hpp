#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "VideoPlayer.hpp"

class Window {
private:
    Gtk::Application *_app;
    Glib::RefPtr<Gtk::Builder> _builder;
    Glib::RefPtr<Gtk::ApplicationWindow> _self;
    std::unique_ptr<VideoPlayer> _player;

    std::array<std::pair<std::string, Glib::RefPtr<Gtk::Button>>, 4> _categoryButtons;

    void setup_video_player_actions();
    void setup_stack_categories();
public:
    Window(Gtk::Application *app, Glib::RefPtr<Gtk::Builder> builder);
    ~Window() = default;

    Glib::RefPtr<Gtk::ApplicationWindow> self() { return _self; }
    void run();
};
