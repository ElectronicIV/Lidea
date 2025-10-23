#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/box.h>
#pragma GCC diagnostic pop

#include "StackCategories/StackCategories.hpp"

class OverlayMain {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::ApplicationWindow *_window;
    Glib::RefPtr<Gtk::Box> _box_main;
    Glib::RefPtr<Gtk::Box> _box_cat;
    StackCategories *_stack_cat;
    sigc::connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    void ui_full_hide();
    void ui_full_show();
    void ui_hide();
    void ui_show();
public:
    OverlayMain(const Glib::RefPtr<Gtk::Builder>& builder, Gtk::ApplicationWindow *window);
    ~OverlayMain() {
        ui_animation_conn.disconnect();
    }
};
