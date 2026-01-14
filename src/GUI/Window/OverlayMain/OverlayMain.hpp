#pragma once

#include <gtkmm/box.h>
#include <sigc++/scoped_connection.h>

#include "Button.hpp"
#include "ListButtonCategory/ListButtonCategory.hpp"

class OverlayMain : public Gtk::Box {
private:
    Glib::RefPtr<Gtk::Box> box_left;
    ListButtonCategory *list_button_category;
    Button *_button_quit;
    Button *_button_search;
    sigc::scoped_connection ui_animation_conn;

    bool is_animating       = false;
    bool is_overlay_visible = true;

    void
    ui_full_hide();
    void
    ui_full_show();

public:
    OverlayMain(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/
    )
        : Gtk::Box(cobject) {};
    ~OverlayMain() = default;

    void
    init();
    void
    ui_hide();
    void
    ui_show();
    void
    play_media(const std::string &uri);
};
