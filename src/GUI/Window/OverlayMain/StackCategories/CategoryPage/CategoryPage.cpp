#include "CategoryPage.hpp"
#include "Globals.hpp"

CategoryPage::CategoryPage(const DB::Category &data)
    : Gtk::Frame(data.name)
    , _list(
          [](const std::string &media) {
              OVERLAY_MAIN->play_media(media);
          },
          data
      ) {
    // scrolled window setup
    _scrolled_window.set_vexpand(true);
    _scrolled_window.set_hexpand(true);
    _scrolled_window.set_child(_list);

    // left panel setup
    _left_panel.append(_preview_image);
    _left_panel.append(_name);
    _left_panel.append(_description);
    _left_panel.set_size_request(200, -1);

    _box.append(_left_panel);
    _box.append(_scrolled_window);

    set_child(_box);
};
