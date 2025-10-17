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
    Glib::RefPtr<Gtk::Box> _box_main;
    Glib::RefPtr<Gtk::Box> _box_cat;
    StackCategories *_stack_cat;
    sigc::connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    bool on_close_request() override;

    void setup_video_player_actions();

    void ui_full_hide();
    void ui_full_show();
    void ui_hide();
    void ui_show();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder, Gtk::Application *app):
        Gtk::ApplicationWindow(cobject),
        _builder(builder),
        _app(app) {}
    ~Window() = default;

    void init();
};
