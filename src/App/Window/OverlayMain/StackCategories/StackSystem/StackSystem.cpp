#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#pragma GCC diagnostic pop

#include "Logger.hpp"

#include "../StackCategories.hpp"
#include "StackSystem.hpp"
#include "ListCategories.hpp"

void StackSystem::init() {
    Glib::RefPtr<Gtk::Button> button_system = _builder->get_object<Gtk::Button>("button_system");
    LOG_ASSERT(button_system);
    button_system->signal_clicked().connect(
        [this]() {
            _stack_categories->set_visible_child("stack_page_system");
        }
    );

    Gtk::Stack *stack_system = _builder->get_widget<Gtk::Stack>("stack_system");

    Glib::RefPtr<Gtk::Button> button_system_profiles = _builder->get_object<Gtk::Button>("button_system_profiles");
    LOG_ASSERT(button_system_profiles);
    button_system_profiles->signal_clicked().connect(
        [stack_system]() {
            stack_system->set_visible_child("stack_page_system_profiles");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_categories = _builder->get_object<Gtk::Button>("button_system_categories");
    LOG_ASSERT(button_system_categories);
    button_system_categories->signal_clicked().connect(
        [stack_system]() {
            stack_system->set_visible_child("stack_page_system_categories");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_profiles_back = _builder->get_object<Gtk::Button>("button_system_profiles_back");
    LOG_ASSERT(button_system_profiles_back);
    button_system_profiles_back->signal_clicked().connect(
        [stack_system]() {
            stack_system->set_visible_child("stack_page_system_main");
        }
    );

    ListCategories *list_system_categories = _builder->get_widget_derived<ListCategories>(_builder, "list_system_categories");
    list_system_categories->init();
}
