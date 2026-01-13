#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Globals.hpp"

#include "ListButtonCategory.hpp"
#include "DB/Schema.hpp"

/**
 * @brief Construct a new LBC::ListRow::ListRow object
 *
 */
LBC::ListRow::ListRow():
    box(Gtk::Orientation::HORIZONTAL, 8) {
    set_child(box);

    icon.set_from_icon_name("emblem-symbolic-link");
    box.append(icon);

    name.set_text("Category Name");
    box.append(name);
}

/**
 * @brief action when it's clicked
 *
 */
void LBC::ListRow::on_clicked() {
    STACK_CATEGORIES->set_visible_child(std::format("stack_category_{}", index));
}

/**
 * @brief init the category list as buttons
 *
 */
void ListButtonCategory::init() {
    _store = Gio::ListStore<LBC::ListEntry>::create();
    _factory = Gtk::SignalListItemFactory::create();

    // Setup widget creation
    _factory->signal_setup().connect(
        [](const Glib::RefPtr<Gtk::ListItem> &item) {
            LBC::ListRow *row = Gtk::make_managed<LBC::ListRow>();
            item->set_child(*row);
        }
    );

    // Bind data
    _factory->signal_bind().connect(
        [](const Glib::RefPtr<Gtk::ListItem> &item) {
            Glib::RefPtr<LBC::ListEntry> entry = std::dynamic_pointer_cast<LBC::ListEntry>(item->get_item());
            LBC::ListRow *row = dynamic_cast<LBC::ListRow*>(item->get_child());
            signal_bind_data(entry, row);
        }
    );

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    _sync_connection = SIGNAL_HUB.lock()->signal_sync_all().connect(
        sigc::mem_fun(*this, &ListButtonCategory::sync)
    );
}

/**
 * @brief Destroy the List Button Category:: List Button Category object
 *
 */
ListButtonCategory::~ListButtonCategory() = default;

/**
 * @brief bind a signal to a data
 *
 * @param entry category to be bound
 * @param row row that is bound with the category
 */
void ListButtonCategory::signal_bind_data(const Glib::RefPtr<LBC::ListEntry> &entry, LBC::ListRow *row) {
    row->index = entry->get_category().id;
    row->icon.set_from_icon_name(entry->get_category().icon);
    row->name.set_text(entry->get_category().name);
}

/**
 * @brief populate the category list with the entries
 *
 */
void ListButtonCategory::sync() {
    _store->remove_all();
    for (const Category &cat : DB->get_all<Category>())
        _store->append(LBC::ListEntry::create(cat));
}
