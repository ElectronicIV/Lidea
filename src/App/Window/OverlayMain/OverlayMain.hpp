#pragma once

#include "glibmm/refptr.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#pragma GCC diagnostic pop

#include "StackCategories/StackCategories.hpp"
#include "ListButtonCategory/ListButtonCategory.hpp"

typedef class Window Window;

class OverlayMain : public Gtk::Box{
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Window *_window;
    Glib::RefPtr<Gtk::Box> box_left;
    ListButtonCategory *list_button_category;
    StackCategories *stack_cat;
    sigc::connection ui_animation_conn;

    bool is_animating = false;
    bool is_overlay_visible = true;

    void ui_full_hide();
    void ui_full_show();
public:
    OverlayMain(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        Window *window):
        Gtk::Box(cobject),
        _builder(builder),
        _window(window) {};
    ~OverlayMain() {
        ui_animation_conn.disconnect();
    }

    void init();
    void ui_hide();
    void ui_show();
    void play_media(const std::string& uri);
};
