#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#pragma GCC diagnostic pop

#include "VideoPlayer.hpp"

class Window : public Gtk::ApplicationWindow {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    std::unique_ptr<VideoPlayer> _player;
    std::array<std::pair<std::string, Glib::RefPtr<Gtk::Button>>, 4> _categoryButtons;

    bool on_close_request() override;

    void setup_video_player_actions();
    void setup_stack_categories();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder, Gtk::Application *app):
        Gtk::ApplicationWindow(cobject),
        _builder(builder),
        _app(app) {}
    ~Window() = default;

    void init();
};
