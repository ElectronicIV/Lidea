#pragma once

#include <giomm/liststore.h>
#include <gtkmm/builder.h>
#include <gtkmm/listview.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/object.h>
#include <gtkmm/signallistitemfactory.h>
#include <gtkmm/box.h>

class A_ListData : public Glib::Object {
public:
    virtual ~A_ListData() = default;
};

class A_ListRow : public Gtk::Box {
public:
    A_ListRow() : Gtk::Box(Gtk::Orientation::HORIZONTAL) {}
    virtual ~A_ListRow() = default;
    virtual void bind_data(const Glib::RefPtr<A_ListData> &/*entry*/) {}
};

class A_ListView : public Gtk::ListView {
private:
    Glib::RefPtr<Gio::ListStore<A_ListData>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;

    virtual void on_activate_item(guint position);
    void clear() {
        _store->remove_all();
    }
public:
    A_ListView(BaseObjectType *cobject, const Glib::RefPtr<Gtk::Builder> &/*builder*/) :
        Gtk::ListView(cobject)
    {
        _store = Gio::ListStore<A_ListData>::create();
        _factory = Gtk::SignalListItemFactory::create();

        // Setup widget creation
        _factory->signal_setup().connect(
            [](const Glib::RefPtr<Gtk::ListItem> &item) {
                A_ListRow *row = Gtk::make_managed<A_ListRow>();
                item->set_child(*row);
            }
        );

        // Bind data
        _factory->signal_bind().connect(
            [](const Glib::RefPtr<Gtk::ListItem> &item) {
                Glib::RefPtr<A_ListData> entry = std::dynamic_pointer_cast<A_ListData>(item->get_item());
                A_ListRow *row = dynamic_cast<A_ListRow*>(item->get_child());
                row->bind_data(entry);
            }
        );

        // set_model(Gtk::NoSelection::create(_store));
        set_model(Gtk::SingleSelection::create(_store));
        set_factory(_factory);

        signal_activate().connect(sigc::mem_fun(*this, &A_ListView::on_activate_item));
    }
    virtual ~A_ListView() = default;
    virtual void sync() = 0;
};
