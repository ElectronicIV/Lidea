#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>
#pragma GCC diagnostic pop

#include "Logger.hpp"

#include "ListButtonCategory.hpp"
#include "DB/Schema.hpp"

LBC::ListRow::ListRow():
    Gtk::Button(),
    //index(0),
    box(Gtk::Orientation::HORIZONTAL, 8) {
    set_child(box);

    icon.set_from_icon_name("emblem-symbolic-link");
    box.append(icon);

    name.set_text("Category Name");
    box.append(name);
}

void LBC::ListRow::on_clicked() {
    stackCategories->set_visible_child(std::format("stack_category_{}", index));
}

void ListButtonCategory::init() {
    _store = Gio::ListStore<LBC::ListEntry>::create();
    LOG_ASSERT(_store);
    _factory = Gtk::SignalListItemFactory::create();
    LOG_ASSERT(_factory);

    // Setup widget creation
    _factory->signal_setup().connect(
        [](const Glib::RefPtr<Gtk::ListItem> &item) {
            LBC::ListRow *row = Gtk::make_managed<LBC::ListRow>();
            item->set_child(*row);
        }
    );

    // Bind data
    _factory->signal_bind().connect(
        [this](const Glib::RefPtr<Gtk::ListItem> &item) {
            Glib::RefPtr<LBC::ListEntry> entry = std::dynamic_pointer_cast<LBC::ListEntry>(item->get_item());
            LOG_ASSERT(entry);
            LBC::ListRow *row = dynamic_cast<LBC::ListRow*>(item->get_child());
            LOG_ASSERT(row);
            signal_bind_data(entry, row);
        }
    );

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    populate();
}

ListButtonCategory::~ListButtonCategory() = default;

void ListButtonCategory::signal_bind_data(const Glib::RefPtr<LBC::ListEntry> &entry, LBC::ListRow *row) {
    row->stackCategories = _stackCategories;
    row->index = entry->get_category().id;
    row->icon.set_from_icon_name(entry->get_category().icon);
    row->name.set_text(entry->get_category().name);
}

void ListButtonCategory::populate() {
    _store->remove_all();
    for (const Category &c : DB->get_all<Category>())
        _store->append(LBC::ListEntry::create(c));
}
