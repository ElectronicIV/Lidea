#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>
#pragma GCC diagnostic pop

#include "ButtonCategory.hpp"

ButtonCategory::ButtonCategory(
    StackCategories* stackCategories,
    const Category &category):
    _stackCategories(stackCategories),
    _category(category) {
    set_name(std::format("button_category_{}", category.id));

    Gtk::Box* box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 8);
    g_assert(box);
    set_child(*box);

    Gtk::Image* image = Gtk::make_managed<Gtk::Image>();
    g_assert(image);
    box->append(*image);
    image->set_from_icon_name(category.icon);

    Gtk::Label* label = Gtk::make_managed<Gtk::Label>(category.name);
    g_assert(label);
    box->append(*label);
}

void ButtonCategory::on_clicked() {
    _stackCategories->set_visible_child(std::format("stack_category_{}", _category.id));
}
