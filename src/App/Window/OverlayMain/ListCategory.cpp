#include <cstddef>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>
#pragma GCC diagnostic pop

#include "ListCategory.hpp"

ListCategory::ListCategory(
    const Glib::RefPtr<Gtk::Builder>& builder,
    std::string category_name,
    std::function<void(const std::string&)> on_item_activated):
    _on_item_activated(on_item_activated) {
    _list_view = builder->get_object<Gtk::ListView>(category_name);
    g_assert(_list_view);

    _store = Gio::ListStore<ListEntry>::create();
    g_assert(_store);
    _factory = Gtk::SignalListItemFactory::create();
    g_assert(_factory);

    // Setup widget creation
    _factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        Gtk::Button *button = Gtk::make_managed<Gtk::Button>();
        item->set_child(*button);

        Gtk::Box *box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 10);
        button->set_child(*box);

        Gtk::Image *viewed_check = Gtk::make_managed<Gtk::Image>();
        viewed_check->set_from_icon_name("checkbox-symbolic");
        box->append(*viewed_check);
        Gtk::Label *title = Gtk::make_managed<Gtk::Label>();
        box->append(*title);
        Gtk::Label *file_size = Gtk::make_managed<Gtk::Label>();
        file_size->set_hexpand(true);
        file_size->set_halign(Gtk::Align::END);
        box->append(*file_size);
    });

    // Bind data
    _factory->signal_bind().connect([this](const Glib::RefPtr<Gtk::ListItem>& item) {
        Glib::RefPtr<ListEntry> entry = std::dynamic_pointer_cast<ListEntry>(item->get_item());
        g_assert(entry);
        Gtk::Button *button = dynamic_cast<Gtk::Button*>(item->get_child());
        g_assert(button);
        button->signal_clicked().connect(
            [this, entry]() {
                _on_item_activated(entry->get_uri());
            }
        );
        Gtk::Box *box = dynamic_cast<Gtk::Box*>(button->get_child());
        g_assert(box);
        Gtk::Label *title = dynamic_cast<Gtk::Label*>(box->get_children()[1]);
        g_assert(title);
        title->set_text(entry->get_name());
        Gtk::Label *file_size = dynamic_cast<Gtk::Label*>(box->get_children()[2]);
        g_assert(file_size);
        constexpr size_t KB = 1024;
        constexpr size_t MB = KB * 1024;
        constexpr size_t GB = MB * 1024;

        size_t i = entry->get_file_size();
        std::string size_text;

        if (i < KB)
            size_text = std::format("{} B", i);
        else if (i < MB)
            size_text = std::format("{:.2f} KB", i / static_cast<double>(KB));
        else if (i < GB)
            size_text = std::format("{:.2f} MB", i / static_cast<double>(MB));
        else
            size_text = std::format("{:.2f} GB", i / static_cast<double>(GB));

        file_size->set_text(size_text);
    });

    _list_view->set_model(Gtk::NoSelection::create(_store));
    _list_view->set_factory(_factory);
}

ListCategory::~ListCategory() = default;

void ListCategory::populate_files(const std::filesystem::path& path) {
    _store->remove_all();
    for (const std::filesystem::directory_entry& f : std::filesystem::directory_iterator(path))
        if (f.is_regular_file())
            _store->append(
                ListEntry::create(
                    f.path().filename().string(),
                    "file://" + f.path().string(),
                    std::filesystem::file_size(f.path())
                )
            );
}
