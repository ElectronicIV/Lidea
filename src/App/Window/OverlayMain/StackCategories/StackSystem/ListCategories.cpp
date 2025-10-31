#include <vector>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>
#pragma GCC diagnostic pop

#include "ListCategories.hpp"
#include "DB/Schema.hpp"

LSC::ListRow::ListRow() : Gtk::Box() {
    set_spacing(8);

    icon_link = Gtk::make_managed<Gtk::Image>();
    icon_link->set_from_icon_name("emblem-symbolic-link");
    append(*icon_link);

    entry_name = Gtk::make_managed<Gtk::Entry>();
    entry_name->set_text("Category Name");
    entry_name->signal_changed().connect(
        [this]() {
            Category category = {
                static_cast<int>(index),
                entry_name->get_text(),
                "emblem-symbolic-link",
                (uri_header->get_selected() == 0),
                (uri_header->get_selected() == 0 ? "file://" : "https://") + uri_content->get_text(),
            };
            DB->update<Category>(category);
        }
    );
    append(*entry_name);

    const std::vector<Glib::ustring> uri_options = {
        "file://",
        "https://"
    };
    uri_header = Gtk::make_managed<Gtk::DropDown>(uri_options);
    uri_header->property_selected_item().signal_changed().connect(
        [this]() {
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

            Category category = {
                static_cast<int>(index),
                entry_name->get_text(),
                "emblem-symbolic-link",
                uri_header->get_selected() == 0,
                (uri_header->get_selected() == 0 ? "file://" : "https://") + uri_content->get_text(),
            };
            DB->update<Category>(category);
        }
    );
    append(*uri_header);

    uri_content = Gtk::make_managed<Gtk::Entry>();
    uri_content->set_hexpand(true);
    uri_content->set_placeholder_text("ex: ~/Videos");
    uri_content->signal_changed().connect(
        [this]() {
            Category category = {
                static_cast<int>(index),
                entry_name->get_text(),
                "emblem-symbolic-link",
                uri_header->get_selected() == 0,
                (uri_header->get_selected() == 0 ? "file://" : "https://") + uri_content->get_text(),
            };
            DB->update<Category>(category);
        }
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

void ListCategories::init() {
    _store = Gio::ListStore<LSC::ListEntry>::create();
    g_assert(_store);
    _factory = Gtk::SignalListItemFactory::create();
    g_assert(_factory);

    // Setup widget creation
    _factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        LSC::ListRow *row = Gtk::make_managed<LSC::ListRow>();
        item->set_child(*row);
    });

    // Bind data
    _factory->signal_bind().connect([this](const Glib::RefPtr<Gtk::ListItem>& item) {
        Glib::RefPtr<LSC::ListEntry> entry = std::dynamic_pointer_cast<LSC::ListEntry>(item->get_item());
        g_assert(entry);
        LSC::ListRow *row = dynamic_cast<LSC::ListRow*>(item->get_child());
        g_assert(row);
        signal_bind_data(entry, row);
    });

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    populate_categories();

    button_add = _builder->get_object<Gtk::Button>("button_system_categories_add");
    g_assert(button_add);
    button_add->signal_clicked().connect(
        [this]() {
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
    );
}

ListCategories::~ListCategories() = default;

void ListCategories::signal_bind_data(const Glib::RefPtr<LSC::ListEntry> &entry, LSC::ListRow *row) {
    const bool is_local = entry->get_category().isLocal;
    row->index = entry->get_category().id;
    row->icon_link->set_from_icon_name(entry->get_category().icon);
    row->entry_name->set_text(entry->get_category().name);
    row->uri_header->set_selected(is_local ? 0 : 1);
    const std::string uri_short = entry->get_category().uri.substr(sizeof("file://") - 1);
    row->uri_content->set_text(uri_short);
}

void ListCategories::populate_categories() {
    _store->remove_all();
    for (const Category& c : DB->get_all<Category>())
        _store->append(LSC::ListEntry::create(c));
}
