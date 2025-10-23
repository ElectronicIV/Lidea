#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "VideoPlayer/VideoPlayer.hpp"
#include "OverlayMain/OverlayMain.hpp"

class Window : public Gtk::ApplicationWindow {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    std::unique_ptr<VideoPlayer> _player;
    std::unique_ptr<OverlayMain> _overlay_main;

    bool on_close_request() override;

    void setup_video_player_actions();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder, Gtk::Application *app):
        Gtk::ApplicationWindow(cobject),
        _builder(builder),
        _app(app) {}
    ~Window() = default;

    void init();
};
