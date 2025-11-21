#include "glib.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#include <gtkmm/scrolledwindow.h>
#pragma GCC diagnostic pop

#include "Logger.hpp"

#include "ListFiles.hpp"
#include "../OverlayMain.hpp"
#include "Search.hpp"
#include "StackCategories.hpp"
#include "StackSystem/StackSystem.hpp"
#include "../../Window.hpp"

void StackCategories::init() {
    StackSystem *stack_system = _builder->get_widget_derived<StackSystem>(_builder, "stack_system", this);
    LOG_ASSERT(stack_system);
    stack_system->init();

    Search *search = _builder->get_widget_derived<Search>(_builder, "box_search_bar", _window,
        [this](const std::string& uri) {
            LOG_INFO("Playing media from search: {}", uri);
            _window->get_video_player()->stop();
            if (!_window->get_video_player()->set_uri(uri)) {
                LOG_ERROR("Failed to set URI: {}", uri);
                return;
            }
            _window->get_video_player()->play();
            _overlay_main->ui_hide();
        }
    );
    LOG_ASSERT(search);
    search->init();
}

void StackCategories::add_category_page(const Category &data) {
    Gtk::Frame *frame = Gtk::make_managed<Gtk::Frame>(data.name);
    LOG_ASSERT(frame);

    Glib::RefPtr<Gtk::StackPage> page = this->add(*frame, std::format("stack_category_{}", data.id));
    LOG_ASSERT(page);
    LOG_INFO("Added category page: '{}'", data.name);

    Gtk::ScrolledWindow *scrolled_window = Gtk::make_managed<Gtk::ScrolledWindow>();
    LOG_ASSERT(scrolled_window);
    scrolled_window->set_vexpand(true);
    frame->set_child(*scrolled_window);

    ListFile *list = Gtk::make_managed<ListFile>(
        this,
        [this](const std::string& uri) {
            LOG_INFO("Playing media: {}", uri);
            _window->get_video_player()->stop();
            if (!_window->get_video_player()->set_uri(uri)) {
                LOG_ERROR("Failed to set URI: {}", uri);
                return;
            }
            _window->get_video_player()->play();
            _overlay_main->ui_hide();
        },
        data
    );
    LOG_ASSERT(list);
    scrolled_window->set_child(*list);
    list->init();

    Glib::RefPtr<Gtk::Button> button_system_profiles_path_update = _builder->get_object<Gtk::Button>("button_system_profiles_path_update");
    LOG_ASSERT(button_system_profiles_path_update);
    Glib::RefPtr<Gtk::Entry> system_profiles_path = _builder->get_object<Gtk::Entry>("system_profiles_path");
    LOG_ASSERT(system_profiles_path);

    button_system_profiles_path_update->signal_clicked().connect(
        [list, system_profiles_path]() {
            const std::string path = system_profiles_path->get_text();
            list->populate_files(std::filesystem::absolute(path).string());
        }
    );
}

void StackCategories::populate() {
    std::vector<Category> categories = DB->get_all<Category>();

    for (const Category &c : categories) {
        const std::string name = std::format("stack_category_{}", c.id);
        if (get_child_by_name(name))
            continue;
        add_category_page(c);
    }
}
