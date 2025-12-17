#pragma once

#include <gtkmm/builder.h>
#include <gtkmm/stack.h>

#include "DB/Schema.hpp"

class StackCategories : public Gtk::Stack {
private:
    sigc::scoped_connection _update_connection;
    sigc::scoped_connection _sync_connection;

    void add_category_page(const Category &data);
public:
    StackCategories(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/);
    ~StackCategories() = default;

    static void init();
    void sync();
};
