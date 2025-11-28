#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#pragma GCC diagnostic pop

#include "global.hpp"
#include "Logger.hpp"

#include "ListCategories.hpp"
#include "StackSystem.hpp"

void StackSystem::init() {
    Glib::RefPtr<Gtk::Button> button_system = BUILDER->get_object<Gtk::Button>("button_system");
    LOG_ASSERT(button_system);
    button_system->signal_clicked().connect(
        []() {
            STACK_CATEGORIES->set_visible_child("stack_page_system");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_profiles = BUILDER->get_object<Gtk::Button>("button_system_profiles");
    LOG_ASSERT(button_system_profiles);
    button_system_profiles->signal_clicked().connect(
        [this]() {
            set_visible_child("stack_page_system_profiles");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_categories = BUILDER->get_object<Gtk::Button>("button_system_categories");
    LOG_ASSERT(button_system_categories);
    button_system_categories->signal_clicked().connect(
        [this]() {
            set_visible_child("stack_page_system_categories");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_profiles_back = BUILDER->get_object<Gtk::Button>("button_system_profiles_back");
    LOG_ASSERT(button_system_profiles_back);
    button_system_profiles_back->signal_clicked().connect(
        [this]() {
            set_visible_child("stack_page_system_main");
        }
    );

    ListCategories *list_categories = BUILDER->get_widget_derived<ListCategories>(BUILDER, "list_system_categories");
    list_categories->init();
}
