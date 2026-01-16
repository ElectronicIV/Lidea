#pragma once

#include <giomm/liststore.h>
#include <gtkmm/builder.h>
#include <gtkmm/listview.h>
#include <gtkmm/singleselection.h>
#include <gtkmm/object.h>
#include <gtkmm/signallistitemfactory.h>
#include <gtkmm/box.h>

#include "SignalHub.hpp"

extern std::weak_ptr<SignalHub> SIGNAL_HUB;

class A_ListData : public Glib::Object {
public:
    virtual ~A_ListData() = default;
};

template<typename T_Data>
class A_ListRow : public Gtk::Box {
    static_assert(std::is_base_of_v<A_ListData, T_Data>, "T_Data must derive from A_ListData");
    template<typename, typename> friend class A_ListView;
private:
    sigc::scoped_connection _on_selected_connection;
public:
    A_ListRow() : Gtk::Box(Gtk::Orientation::HORIZONTAL) {}
    virtual ~A_ListRow() = default;
    virtual void bind_data(const Glib::RefPtr<T_Data> &/*entry*/) = 0;
};

template <typename T_Data, typename T_Row>
class A_ListView : public Gtk::ListView {
    static_assert(std::is_base_of_v<A_ListData, T_Data>, "T_Data must derive from A_ListData");
    static_assert(std::is_base_of_v<A_ListRow<T_Data>, T_Row>, "T_Row must derive from A_ListRow");
private:
    void init() {
        _store = Gio::ListStore<T_Data>::create();
        _factory = Gtk::SignalListItemFactory::create();

        // Setup widget creation
        _factory->signal_setup().connect(
            [](const Glib::RefPtr<Gtk::ListItem> &item) {
                T_Row *row = Gtk::make_managed<T_Row>();
                item->set_child(*row);
            }
        );

        // Bind data
        _factory->signal_bind().connect(
            [this](const Glib::RefPtr<Gtk::ListItem> &item) {
                Glib::RefPtr<T_Data> entry = std::dynamic_pointer_cast<T_Data>(item->get_item());
                T_Row *row = dynamic_cast<T_Row*>(item->get_child());
                row->bind_data(entry);

                row->_on_selected_connection = item->property_selected().signal_changed().connect(
                    [this, item]() {
                        if (item->get_selected())
                            on_select_item(item->get_position());
                    }
                );
            }
        );

        // set_model(Gtk::NoSelection::create(_store));
        set_model(Gtk::SingleSelection::create(_store));
        set_factory(_factory);

        signal_activate().connect(sigc::mem_fun(*this, &A_ListView::on_activate_item));
        _sync_connection = SIGNAL_HUB.lock()->signal_sync_all().connect(
            sigc::mem_fun(*this, &A_ListView::sync)
        );
    }
protected:
    Glib::RefPtr<Gio::ListStore<T_Data>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;
    sigc::scoped_connection _sync_connection;

    virtual void on_activate_item(guint position) = 0;
    virtual void on_select_item(guint position)  = 0;
    void clear() {
        _store->remove_all();
    }
public:
    A_ListView() {
        init();
    }
    A_ListView(BaseObjectType *cobject, const Glib::RefPtr<Gtk::Builder> &/*builder*/) :
        Gtk::ListView(cobject)
    {
        init();
    }

    virtual ~A_ListView() = default;
    virtual void sync() = 0;
};
