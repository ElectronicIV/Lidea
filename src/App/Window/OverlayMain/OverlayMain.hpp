#pragma once

#include "glibmm/refptr.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#pragma GCC diagnostic pop

#include "ListButtonCategory/ListButtonCategory.hpp"

class OverlayMain : public Gtk::Box{
private:
    Glib::RefPtr<Gtk::Box> box_left;
    ListButtonCategory *list_button_category;
    sigc::connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    void ui_full_hide();
    void ui_full_show();
public:
    OverlayMain(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::Box(cobject) {};
    ~OverlayMain() {
        ui_animation_conn.disconnect();
    }

    void init();
    void ui_hide();
    void ui_show();
    void play_media(const std::string& uri);
};
