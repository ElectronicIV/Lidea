#pragma once

#include <cstddef>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/dropdown.h>
#include <gtkmm/entry.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/listview.h>
#include <giomm/liststore.h>
#include <gtkmm/signallistitemfactory.h>
#pragma GCC diagnostic pop

#include "DB/Schema.hpp"

// LIST_SYSTEM_CATEGORIES
namespace LSC {

    class ListEntry : public Glib::Object {
    private:
        Category _category;
    public:
        ListEntry(const Category& category):
            _category(category) {}

        static Glib::RefPtr<ListEntry> create(const Category& category) {
            return Glib::make_refptr_for_instance<ListEntry>(new ListEntry(category));
        }

        const Category &get_category() const { return _category; }
    };

    class ListRow : public Gtk::Box {
    private:
        void update_category();
        void on_uri_header_changed();
    public:
        size_t index;

        Gtk::Image* icon_link;
        Gtk::Entry* entry_name;
        Gtk::DropDown* uri_header;
        Gtk::Entry* uri_content;
        Gtk::Button* button_delete;

        ListRow();
    };

}

class ListCategories : public Gtk::ListView {
private:
    Glib::RefPtr<Gio::ListStore<LSC::ListEntry>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;
    Glib::RefPtr<Gtk::Builder> _builder;
    Glib::RefPtr<Gtk::Button> button_add;

    void add_category();
    void signal_bind_data(const Glib::RefPtr<LSC::ListEntry> &entry, LSC::ListRow *row);
public:
    ListCategories(
        BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder) :
        Gtk::ListView(cobject),
        _builder(builder)
    {}
    ~ListCategories();

    void init();
    void populate_categories();
};
