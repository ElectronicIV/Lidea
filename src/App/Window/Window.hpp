#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/box.h>
#pragma GCC diagnostic pop

#include "VideoPlayer/VideoPlayer.hpp"
#include "StackCategories/StackCategories.hpp"

class Window : public Gtk::ApplicationWindow {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    std::unique_ptr<VideoPlayer> _player;
    Glib::RefPtr<Gtk::Box> _boxCategories;
    StackCategories *_stackCategories;


    bool is_animating = false;
    bool is_overlay_visible = true;

    bool on_close_request() override;

    void setup_video_player_actions();
    void animate_slide_fade_in();
    void animate_slide_fade_out();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder, Gtk::Application *app):
        Gtk::ApplicationWindow(cobject),
        _builder(builder),
        _app(app) {}
    ~Window() = default;

    void init();
};
