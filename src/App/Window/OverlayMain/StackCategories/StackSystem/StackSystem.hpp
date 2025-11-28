#pragma once

#include <gtkmm/builder.h>
#include <gtkmm/stack.h>

#include "DB/Schema.hpp"

class StackSystem : public Gtk::Stack {
public:
    StackSystem(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::Stack(cobject) {};
    ~StackSystem() = default;

    void init();
    void add_category_page(const Category &c);
};
