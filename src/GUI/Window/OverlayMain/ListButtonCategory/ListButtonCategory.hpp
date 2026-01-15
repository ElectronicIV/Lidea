#pragma once

#include <cstddef>
#include <utility>

#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>

#include "A_ListView.hpp"
#include "DB/Schema.hpp"

// LIST_BUTTON_CATEGORIES
namespace LBC {

class ListData : public A_ListData {
private:
    Category _category;

public:
    ListData(Category category)
        : _category(std::move(category)) {}

    static Glib::RefPtr<ListData>
    create(const Category &category) {
        return Glib::make_refptr_for_instance<ListData>(new ListData(category));
    }

    const Category &
    get_category() const {
        return _category;
    }
};

class ListRow : public A_ListRow<ListData> {
public:
    size_t index;

    Gtk::Image icon;
    Gtk::Label name;

    ListRow();

    void
    bind_data(const Glib::RefPtr<ListData> &item) override;
};

} // namespace LBC

class ListButtonCategory : public A_ListView<LBC::ListData, LBC::ListRow> {
private:
    static void
    signal_bind_data(const Glib::RefPtr<LBC::ListData> &entry, LBC::ListRow *row);
    static void
    on_bind_item(const Glib::RefPtr<Gtk::ListItem> &item);

    void
    on_activate_item(guint position) override;

public:
    ListButtonCategory(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/
    );
    ~ListButtonCategory() = default;

    void
    sync() override;
};
