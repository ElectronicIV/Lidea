#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Globals.hpp"

#include "DB/Schema.hpp"
#include "ListButtonCategory.hpp"

namespace LBC {

ListRow::ListRow() {
    set_margin(8);
    set_spacing(8);

    icon.set_from_icon_name("emblem-symbolic-link");
    append(icon);

    name.set_text("DB::Category Name");
    append(name);
}

void
ListRow::bind_data(const Glib::RefPtr<ListData> &item) {
    index = item->get_category().id;
    icon.set_from_icon_name(item->get_category().icon);
    name.set_text(item->get_category().name);
}

} // namespace LBC

ListButtonCategory::ListButtonCategory(
    BaseObjectType *cobject,
    const Glib::RefPtr<Gtk::Builder> &builder
)
    : A_ListView<LBC::ListData, LBC::ListRow>(cobject, builder) {
    sync();
}

void
ListButtonCategory::on_activate_item(guint position) {
    auto data = std::dynamic_pointer_cast<LBC::ListData>(_store->get_item(position));
    STACK_CATEGORIES->set_visible_child(std::format("stack_category_{}", data->get_category().id));
}

/**
 * @brief populate the category list with the entries
 */
void
ListButtonCategory::sync() {
    _store->remove_all();
    for (const DB::Category &cat : DB::DB->get_all<DB::Category>())
        _store->append(LBC::ListData::create(cat));
}
