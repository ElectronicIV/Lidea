#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "DB/Schema.hpp"

class StackCategories : public Gtk::Stack {
private:
    void add_category_page(const Category &c);
public:
    StackCategories(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::Stack(cobject) {};
    ~StackCategories() = default;

    void init();
    void populate();
};
