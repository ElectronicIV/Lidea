#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "DB/Schema.hpp"

typedef class StackCategories StackCategories;

class StackSystem : public Gtk::Stack {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    StackCategories *_stack_categories;
public:
    StackSystem(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        StackCategories * stack_categories) :
        Gtk::Stack(cobject),
        _builder(builder),
        _stack_categories(stack_categories) {};
    ~StackSystem() = default;

    void init();
    void add_category_page(const Category &c);
};
