#pragma once

#include <cstddef>
#include <utility>

#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/listview.h>
#include <giomm/liststore.h>
#include <gtkmm/signallistitemfactory.h>

#include "DB/Schema.hpp"

// LIST_BUTTON_CATEGORIES
namespace LBC {

    class ListEntry : public Glib::Object {
    private:
        Category _category;
    public:
        ListEntry(Category category):
            _category(std::move(category)) {}

        static Glib::RefPtr<ListEntry> create(const Category& category) {
            return Glib::make_refptr_for_instance<ListEntry>(new ListEntry(category));
        }

        const Category &get_category() const { return _category; }
    };

    class ListRow : public Gtk::Button {
    public:
        size_t index;
        Gtk::Box box;
        Gtk::Image icon;
        Gtk::Label name;

        ListRow();

        void on_clicked() override;
    };

} // namespace LBC

class ListButtonCategory : public Gtk::ListView {
private:
    Glib::RefPtr<Gio::ListStore<LBC::ListEntry>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;
    sigc::scoped_connection _sync_connection;

    static void signal_bind_data(const Glib::RefPtr<LBC::ListEntry> &entry, LBC::ListRow *row);
    static void on_bind_item(const Glib::RefPtr<Gtk::ListItem> &item);
public:
    ListButtonCategory(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/) :
        Gtk::ListView(cobject)
    {}
    ~ListButtonCategory();

    void init();
    void sync();
};

