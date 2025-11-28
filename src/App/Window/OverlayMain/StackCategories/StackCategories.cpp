#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#include <gtkmm/scrolledwindow.h>
#pragma GCC diagnostic pop

#include "global.hpp"
#include "Logger.hpp"

#include "ListFiles.hpp"
#include "Search.hpp"
#include "StackCategories.hpp"
#include "StackSystem/StackSystem.hpp"

void StackCategories::init() {
    StackSystem *stack_system(BUILDER->get_widget_derived<StackSystem>(BUILDER, "stack_system"));
    stack_system->init();

    Search *search = BUILDER->get_widget_derived<Search>(BUILDER, "box_search_bar",
        [](const std::string& uri) { OVERLAY_MAIN->play_media(uri); }
    );
    LOG_ASSERT(search);
    search->init();
}

void StackCategories::add_category_page(const Category &data) {
    Gtk::Frame *frame = Gtk::make_managed<Gtk::Frame>(data.name);
    LOG_ASSERT(frame);

    Glib::RefPtr<Gtk::StackPage> page = add(*frame, std::format("stack_category_{}", data.id));
    LOG_ASSERT(page);
    LOG_INFO("Added category page: '{}'", data.name);

    Gtk::ScrolledWindow *scrolled_window = Gtk::make_managed<Gtk::ScrolledWindow>();
    LOG_ASSERT(scrolled_window);
    scrolled_window->set_vexpand(true);
    frame->set_child(*scrolled_window);

    ListFile *list = Gtk::make_managed<ListFile>(
        this,
        [](const std::string& media) { OVERLAY_MAIN->play_media(media); },
        data
    );
    LOG_ASSERT(list);
    scrolled_window->set_child(*list);
    list->init();

    Glib::RefPtr<Gtk::Button> button_system_profiles_path_update = BUILDER->get_object<Gtk::Button>("button_system_profiles_path_update");
    LOG_ASSERT(button_system_profiles_path_update);
    Glib::RefPtr<Gtk::Entry> system_profiles_path = BUILDER->get_object<Gtk::Entry>("system_profiles_path");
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
