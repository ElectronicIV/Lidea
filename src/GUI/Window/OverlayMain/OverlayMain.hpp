#pragma once

#include <gtkmm/box.h>

#include "ListButtonCategory/ListButtonCategory.hpp"
#include "sigc++/scoped_connection.h"

class OverlayMain : public Gtk::Box{
private:
    Glib::RefPtr<Gtk::Box> box_left;
    ListButtonCategory *list_button_category;
    sigc::scoped_connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    void ui_full_hide();
    void ui_full_show();
public:
    OverlayMain(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::Box(cobject) {};
    ~OverlayMain() = default;

    void init();
    void ui_hide();
    void ui_show();
    void play_media(const std::string& uri);
};
