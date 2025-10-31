#include <iostream>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#pragma GCC diagnostic pop

#include "StackCategories.hpp"
#include "../OverlayMain.hpp"
#include "../../Window.hpp"
#include "ListCategory.hpp"

void StackCategories::init() {
    Glib::RefPtr<Gtk::Button> button_system = _builder->get_object<Gtk::Button>("button_system");
    g_assert(button_system);
    button_system->signal_clicked().connect(
        [this]() {
            set_visible_child("stack_page_system");
        }
    );

    Gtk::Stack *stack_system = _builder->get_widget<Gtk::Stack>("stack_system");

    Glib::RefPtr<Gtk::Button> button_system_profiles = _builder->get_object<Gtk::Button>("button_system_profiles");
    g_assert(button_system_profiles);
    button_system_profiles->signal_clicked().connect(
        [stack_system]() {
            stack_system->set_visible_child("stack_page_system_profiles");
        }
    );

    Glib::RefPtr<Gtk::Button> button_system_profiles_back = _builder->get_object<Gtk::Button>("button_system_profiles_back");
    g_assert(button_system_profiles_back);
    button_system_profiles_back->signal_clicked().connect(
        [stack_system]() {
            stack_system->set_visible_child("stack_page_system_main");
        }
    );
}

void StackCategories::add_category_page(const Category &data) {
    Gtk::Frame *frame = Gtk::make_managed<Gtk::Frame>(data.name);

    Glib::RefPtr<Gtk::StackPage> p = this->add(*frame, std::format("stack_category_{}", data.id));

    ListCategory *category = Gtk::make_managed<ListCategory>(
        this,
        [this](const std::string& uri) {
            std::cerr << "Playing media: " << uri << std::endl;
            _window->get_video_player()->stop();
            _window->get_video_player()->set_uri(uri);
            _window->get_video_player()->play();
            _overlay_main->ui_hide();
        },
        data
    );
    frame->set_child(*category);
    category->init();

    Glib::RefPtr<Gtk::Button> button_system_profiles_path_update = _builder->get_object<Gtk::Button>("button_system_profiles_path_update");
    g_assert(button_system_profiles_path_update);
    Glib::RefPtr<Gtk::Entry> system_profiles_path = _builder->get_object<Gtk::Entry>("system_profiles_path");
    g_assert(system_profiles_path);

    button_system_profiles_path_update->signal_clicked().connect(
        [category, system_profiles_path]() {
            const std::string path = system_profiles_path->get_text();
            category->populate_files(std::filesystem::absolute(path).string());
        }
    );
}
