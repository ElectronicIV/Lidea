#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

class StackCategories : public Gtk::Stack {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    std::array<std::pair<std::string, Glib::RefPtr<Gtk::Button>>, 4> _categoryButtons;
public:
    StackCategories(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder):
        Gtk::Stack(cobject),
        _builder(builder) {};
    ~StackCategories() = default;
    void init();
};
