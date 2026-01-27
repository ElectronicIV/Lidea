#include <gtkmm/box.h>
#include <gtkmm/frame.h>
#include <gtkmm/scrolledwindow.h>

#include "ListFiles.hpp"
#include "gtkmm/enums.h"
#include "gtkmm/picture.h"

class CategoryPage : public Gtk::Frame {
private:
    Gtk::Box _box;
    Gtk::Box _left_panel{ Gtk::Orientation::VERTICAL, 10 };
    Gtk::Picture _preview_image;
    Gtk::Label _name{ "---" };
    Gtk::Label _description{ "---" };
    Gtk::ScrolledWindow _scrolled_window;
    ListFile _list;

public:
    CategoryPage(const DB::Category &data);
    ~CategoryPage() = default;
};
