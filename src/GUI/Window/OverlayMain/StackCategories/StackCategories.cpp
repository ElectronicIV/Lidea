#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#include <gtkmm/scrolledwindow.h>

#include <algorithm>

#include "Globals.hpp"
#include "Logger.hpp"

#include "ListFiles.hpp"
#include "Search.hpp"
#include "StackCategories.hpp"
#include "StackSystem/StackSystem.hpp"

/**
 * @brief play a media
 *
 * @param uri media to be played
 */
StackSystem *STACK_SYSTEM = nullptr;

StackCategories::StackCategories(
    BaseObjectType *cobject,
    const Glib::RefPtr<Gtk::Builder> & /*builder*/
)
    : Gtk::Stack(cobject) {
    // TODO: create update signal
    // _update_connection =
    // SIGNAL_HUB.lock()->signal_update_categories().connect(
    //     sigc::mem_fun(*this, &StackCategories::sync)
    // );
    _sync_connection =
        SIGNAL_HUB.lock()->signal_sync_all().connect(sigc::mem_fun(*this, &StackCategories::sync));
}

static void
play_media_callback(const std::string &uri) {
    OVERLAY_MAIN->play_media(uri);
}

/**
 * @brief init the stack system
 *
 */
void
StackCategories::init() {
    STACK_SYSTEM = Builder::get_derived<StackSystem>("stack_system");
    STACK_SYSTEM->init();

    Search *search = Builder::get_derived<Search>("box_search_bar", &play_media_callback);
    search->init();
}

/**
 * @brief add a category page to the list
 *
 * @param data new category to be added
 */
void
StackCategories::add_category_page(const DB::Category &data) {
    Gtk::Frame *frame                 = Gtk::make_managed<Gtk::Frame>(data.name);
    Glib::RefPtr<Gtk::StackPage> page = add(*frame, std::format("stack_category_{}", data.id));
    LOG_INFO("Added category page: '{}'", data.name);

    Gtk::ScrolledWindow *scrolled_window = Gtk::make_managed<Gtk::ScrolledWindow>();
    scrolled_window->set_vexpand(true);
    frame->set_child(*scrolled_window);

    ListFile *list = Gtk::make_managed<ListFile>(
        [](const std::string &media) {
            OVERLAY_MAIN->play_media(media);
        },
        data
    );
    scrolled_window->set_child(*list);

    Glib::RefPtr<Gtk::Entry> system_profiles_path =
        Builder::get_object<Gtk::Entry>("system_profiles_path");
    _button_system_profiles_path_update = Builder::get_derived<Button>(
        "button_system_profiles_path_update",
        [list, system_profiles_path]() {
            const std::string path = system_profiles_path->get_text();
            list->populate_files(std::filesystem::absolute(path).string());
        }
    );
}

/**
 * @brief synchronize categories with database
 *
 */
void
StackCategories::sync() {
    std::vector<DB::Category> categories = DB::DB->get_all<DB::Category>();

    // Remove deleted categories
    std::vector<Gtk::Widget *> to_remove;
    for (Gtk::Widget *child : get_children()) {
        std::string name = child->get_name();
        if (!name.starts_with("stack_category_"))
            continue;
        int cat_id = std::stoi(name.substr(sizeof("stack_category_") - 1));
        auto itr   = std::ranges::find_if(categories, [cat_id](const DB::Category &cat) {
            return cat.id == cat_id;
        });
        if (itr == categories.end())
            to_remove.push_back(child);
    }
    for (Gtk::Widget *child : to_remove) {
        LOG_INFO("Removing category page: '{}'", child->get_name());
        remove(*child);
    }

    for (const DB::Category &cat : categories) {
        const std::string name = std::format("stack_category_{}", cat.id);
        if (get_child_by_name(name) != nullptr)
            continue;
        add_category_page(cat);
    }
}
