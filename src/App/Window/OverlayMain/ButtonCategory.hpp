#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#pragma GCC diagnostic pop

#include "StackCategories/StackCategories.hpp"

class ButtonCategory : public Gtk::Button {
private:
    StackCategories *_stackCategories;
    Category _category;

    void on_clicked() override;
public:
    ButtonCategory(
        StackCategories* stackCategories,
        const Category &category);
    ~ButtonCategory() = default;
    void init();
};
