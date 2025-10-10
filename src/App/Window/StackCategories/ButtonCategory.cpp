#include "ButtonCategory.hpp"

void ButtonCategory::on_clicked() {
    Gtk::Widget *child = _stackCategories->get_child_by_name(_categoryName);
    g_assert(child);
    _stackCategories->set_visible_child(*child);
}
