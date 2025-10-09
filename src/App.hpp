#pragma once

#include <memory>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#pragma GCC diagnostic pop

#include "VideoPlayer.hpp"

class App : public Gtk::Application {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    std::unique_ptr<VideoPlayer> _player;
    std::array<std::pair<std::string, Glib::RefPtr<Gtk::Button>>, 4> _categoryButtons;
    App() : Gtk::Application("eu.epitech.lidea") {}

    void on_activate() override;

    void setup_video_player_actions();
    void setup_stack_categories();
public:
    static Glib::RefPtr<App> create() {
        return Glib::RefPtr<App>(new App());
    }
};
