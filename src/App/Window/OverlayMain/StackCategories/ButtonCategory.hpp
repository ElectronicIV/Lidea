#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

class ButtonCategory : public Gtk::Button {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Stack* _stackCategories;
    std::string _categoryName;

    void on_clicked() override;
public:
    ButtonCategory(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        Gtk::Stack* stackCategories,
        const std::string &categoryName):
        Gtk::Button(cobject),
        _builder(builder),
        _stackCategories(stackCategories),
        _categoryName(categoryName) {};
    ~ButtonCategory() = default;
    void init();
};
