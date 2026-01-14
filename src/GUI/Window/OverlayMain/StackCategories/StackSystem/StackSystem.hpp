#pragma once

#include <gtkmm/builder.h>
#include <gtkmm/stack.h>

#include "DB/Schema.hpp"

#include "ListCategories.hpp"

class StackSystem : public Gtk::Stack {
private:
    ListCategories *list_categories;
    Button *_button_system;
    Button *_button_system_profiles;
    Button *_button_system_categories;

public:
    StackSystem(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/
    )
        : Gtk::Stack(cobject) {};
    ~StackSystem() = default;

    void
    init();
    void
    add_category_page(const Category &c);
};
