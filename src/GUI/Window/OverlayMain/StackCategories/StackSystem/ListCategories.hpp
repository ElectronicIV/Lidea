#pragma once

#include <cstddef>
#include <utility>

#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/dropdown.h>
#include <gtkmm/entry.h>
#include <gtkmm/image.h>
#include <gtkmm/listview.h>

#include "DB/Schema.hpp"

#include "A_ListView.hpp"
#include "Button.hpp"

// LIST_SYSTEM_CATEGORIES
namespace LSC {

    class ListData : public A_ListData {
    private:
        Category _category;
    public:
        ListData(Category category):
            _category(std::move(category)) {}

        static Glib::RefPtr<ListData> create(const Category& category) {
            return Glib::make_refptr_for_instance<ListData>(new ListData(category));
        }

        const Category &get_category() const { return _category; }
    };

    class ListRow : public A_ListRow<ListData> {
    private:
        void update_category() const;
        void on_uri_header_changed();
    public:
        size_t index;

        Gtk::Image* icon_link;
        Gtk::Entry* entry_name;
        Gtk::DropDown* uri_header;
        Gtk::Entry* uri_content;
        Gtk::Button* button_delete;

        ListRow();

        void bind_data(const Glib::RefPtr<ListData> &item) override;
    };

}

class ListCategories : public A_ListView<LSC::ListData, LSC::ListRow> {
private:
    Button *button_add;
    Button *button_back;
    Button *button_apply;

    static
    void signal_bind_data(const Glib::RefPtr<LSC::ListData> &entry, LSC::ListRow *row);
    void on_activate_item(guint position) override;
public:
    ListCategories(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> &builder);
    ~ListCategories() = default;

    void sync() override;
};
