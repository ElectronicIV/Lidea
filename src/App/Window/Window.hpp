#pragma once

#include <memory>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "VideoPlayer/VideoPlayer.hpp"
#include "OverlayMain/OverlayMain.hpp"

class Window : public Gtk::ApplicationWindow {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    std::shared_ptr<VideoPlayer> player;
    OverlayMain *overlay_main;

    bool on_close_request() override;

    void setup_video_player_actions();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder, Gtk::Application *app):
        Gtk::ApplicationWindow(cobject),
        _builder(builder),
        _app(app) {}
    ~Window() = default;

    VideoPlayer* get_video_player() const {
        return player.get();
    }

    void init();
};
