#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "DB/Schema.hpp"

typedef class Window Window;
typedef class OverlayMain OverlayMain;

class StackCategories : public Gtk::Stack {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Window *_window;
    OverlayMain *_overlay_main;

    void add_category_page(const Category &c);
public:
    StackCategories(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        Window *window,
        OverlayMain *overlay_main) :
        Gtk::Stack(cobject),
        _builder(builder),
        _window(window),
        _overlay_main(overlay_main) {};
    ~StackCategories() = default;

    void init();
    void populate();
};
