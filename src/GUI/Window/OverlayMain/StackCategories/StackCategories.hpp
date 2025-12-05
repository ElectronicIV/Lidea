#pragma once

#include <gtkmm/builder.h>
#include <gtkmm/stack.h>

#include "DB/Schema.hpp"

class StackCategories : public Gtk::Stack {
private:
    void add_category_page(const Category &data);
public:
    StackCategories(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::Stack(cobject) {};
    ~StackCategories() = default;

    static void init();
    void populate();
};
