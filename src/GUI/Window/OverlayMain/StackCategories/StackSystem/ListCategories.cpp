#include <cstddef>
#include <vector>

#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Globals.hpp"

#include "ListCategories.hpp"
#include "DB/Schema.hpp"
#include "Logger.hpp"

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

    void ListRow::bind_data(const Glib::RefPtr<ListData> &item) {
        const bool is_local = item->get_category().isLocal;
        index = item->get_category().id;
        icon_link->set_from_icon_name(item->get_category().icon);
        entry_name->set_text(item->get_category().name);
        uri_header->set_selected(is_local ? 0 : 1);
        const std::string uri_short = item->get_category().uri.substr(sizeof("file://") - 1);
        uri_content->set_text(uri_short);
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

ListCategories::ListCategories(BaseObjectType *cobject, const Glib::RefPtr<Gtk::Builder>& builder) :
    A_ListView<LSC::ListData, LSC::ListRow>(cobject, builder) {

    sync();

    button_add = Builder::get_derived<Button>(
        "button_system_categories_add",
        [this]() {
            Category new_category = {
                1,
                "New Category",
                "file://",
                true,
                "file://"
            };
            DB->insert<Category>(new_category);
            sync();
        }
    );

    button_back = Builder::get_derived<Button>(
        "button_system_categories_back",
        []() {
            STACK_SYSTEM->set_visible_child("stack_page_system_main");
        }
    );

    button_apply = Builder::get_derived<Button>(
        "button_system_categories_apply",
        [this]() {
            std::vector<Category> categories;
            categories.reserve(_store->get_n_items());
            for (size_t i = 0; i < _store->get_n_items(); i++) {
                Glib::RefPtr<LSC::ListData> data = _store->get_item(i);
                categories.push_back(data->get_category());
            }
            SIGNAL_HUB.lock()->signal_update_categories().emit(categories);
            LOG_WARN("TODO: Apply system profiles changes");
        }
    );
}

void ListCategories::on_activate_item(guint /*position*/) {
    LOG_WARN("Not implemented yet"); // TODO
}

void ListCategories::sync() {
    _store->remove_all();
    for (const Category& cat : DB->get_all<Category>())
        _store->append(LSC::ListData::create(cat));
}
