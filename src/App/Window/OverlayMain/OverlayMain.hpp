#pragma once

#include "glibmm/refptr.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/box.h>
#pragma GCC diagnostic pop

#include "StackCategories/StackCategories.hpp"
#include "../VideoPlayer/VideoPlayer.hpp"
#include "ListCategory.hpp"

class OverlayMain : public Gtk::Box{
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::ApplicationWindow *_window;
    std::shared_ptr<VideoPlayer> _video_player;
    Glib::RefPtr<Gtk::Box> _box_cat;
    StackCategories *_stack_cat;
    std::unique_ptr<ListCategory> _category_movies;
    sigc::connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    void ui_full_hide();
    void ui_full_show();
    void ui_hide();
    void ui_show();
public:
    OverlayMain(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        Gtk::ApplicationWindow *window,
        std::shared_ptr<VideoPlayer> video_player):
        Gtk::Box(cobject),
        _builder(builder),
        _window(window),
        _video_player(video_player) {};
    ~OverlayMain() {
        ui_animation_conn.disconnect();
    }

    void init();
};
