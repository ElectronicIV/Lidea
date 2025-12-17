#include <vector>

#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Globals.hpp"

#include "ListCategories.hpp"
#include "DB/Schema.hpp"

namespace LSC {
    /**
     * @brief Construct a new List Row:: List Row object
     *
     */
    ListRow::ListRow() {
        set_spacing(8);

        icon_link = Gtk::make_managed<Gtk::Image>();
        icon_link->set_from_icon_name("emblem-symbolic-link");
        append(*icon_link);

        entry_name = Gtk::make_managed<Gtk::Entry>();
        entry_name->set_text("Category Name");
        entry_name->signal_changed().connect(
            sigc::mem_fun(*this, &ListRow::update_category)
        );
        append(*entry_name);

        const std::vector<Glib::ustring> uri_options = {
            "file://",
            "https://"
        };
        uri_header = Gtk::make_managed<Gtk::DropDown>(uri_options);
        uri_header->property_selected_item().signal_changed().connect(
            sigc::mem_fun(*this, &ListRow::on_uri_header_changed)
        );
        append(*uri_header);

        uri_content = Gtk::make_managed<Gtk::Entry>();
        uri_content->set_hexpand(true);
        uri_content->set_placeholder_text("ex: ~/Videos");
        uri_content->signal_changed().connect(
            sigc::mem_fun(*this, &ListRow::update_category)
        );
        append(*uri_content);

        button_delete = Gtk::make_managed<Gtk::Button>();
        button_delete->set_icon_name("edit-delete-symbolic");
        button_delete->signal_clicked().connect(
            [this]() {
                DB->remove<Category>(index);
            }
        );
        append(*button_delete);
    }

    /**
     * @brief update a category
     *
     */
    void ListRow::update_category() const {
        std::string uri;
        if (uri_header->get_selected() == 0)
            uri = "file://";
        else
            uri = "https://";
        uri += uri_content->get_text();
        Category category = {
            static_cast<int>(index),
            entry_name->get_text(),
            icon_link->get_icon_name(),
            (uri_header->get_selected() == 0),
            uri,
        };
        DB->update<Category>(category);
    }

    /**
     * @brief change header based on uri
     *
     */
    void ListRow::on_uri_header_changed() {
        switch (uri_header->get_selected()) {
            case 0:
                icon_link->set_from_icon_name("folder-symbolic");
                break;
            case 1:
                icon_link->set_from_icon_name("network-server-symbolic");
                break;
            default:
                icon_link->set_from_icon_name("emblem-symbolic-link");
                break;
        }

        update_category();
    }

} // namespace LSC

/**
 * @brief Destroy the List Categories:: List Categories object
 *
 */
ListCategories::~ListCategories() = default;

/**
 * @brief init the list category
 *
 */
void ListCategories::init() {
    _store = Gio::ListStore<LSC::ListEntry>::create();
    _factory = Gtk::SignalListItemFactory::create();

    // Setup widget creation
    _factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        LSC::ListRow *row = Gtk::make_managed<LSC::ListRow>();
        item->set_child(*row);
    });

    // Bind data
    _factory->signal_bind().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        Glib::RefPtr<LSC::ListEntry> entry = std::dynamic_pointer_cast<LSC::ListEntry>(item->get_item());
        LSC::ListRow *row = dynamic_cast<LSC::ListRow*>(item->get_child());
        signal_bind_data(entry, row);
    });

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    populate_categories();

    button_add = Builder::get_object<Gtk::Button>("button_system_categories_add");
    button_add->signal_clicked().connect(
        sigc::mem_fun(*this, &ListCategories::add_category)
    );
}

/**
 * @brief add a new category
 *
 */
void ListCategories::add_category() {
    Category new_category = {
        1,
        "New Category",
        "file://",
        true,
        "file://"
    };
    DB->insert<Category>(new_category);
    populate_categories();
}

/**
 * @brief bind a list category to a row
 *
 * @param entry list entry to be bound
 * @param row row to be bound
 */
void ListCategories::signal_bind_data(const Glib::RefPtr<LSC::ListEntry> &entry, LSC::ListRow *row) {
    const bool is_local = entry->get_category().isLocal;
    row->index = entry->get_category().id;
    row->icon_link->set_from_icon_name(entry->get_category().icon);
    row->entry_name->set_text(entry->get_category().name);
    row->uri_header->set_selected(is_local ? 0 : 1);
    const std::string uri_short = entry->get_category().uri.substr(sizeof("file://") - 1);
    row->uri_content->set_text(uri_short);
}

/**
 * @brief populate categories with content inside the database
 *
 */
void ListCategories::populate_categories() {
    _store->remove_all();
    for (const Category& cat : DB->get_all<Category>())
        _store->append(LSC::ListEntry::create(cat));
}
