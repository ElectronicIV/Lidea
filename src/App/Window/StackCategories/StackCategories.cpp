#include "StackCategories.hpp"

void StackCategories::init() {
    _categoryButtons = {
        std::make_pair("stack_page_movies", _builder->get_object<Gtk::Button>("button_movies")),
        std::make_pair("stack_page_series", _builder->get_object<Gtk::Button>("button_series")),
        std::make_pair("stack_page_musics", _builder->get_object<Gtk::Button>("button_music")),
        std::make_pair("stack_page_images", _builder->get_object<Gtk::Button>("button_images"))
    };

    // Connect button signals
    for (size_t i = 0; i < _categoryButtons.size(); ++i) {
        g_assert(_categoryButtons[i].second);
        std::string name = _categoryButtons[i].first;
        _categoryButtons[i].second->signal_clicked().connect(
            [this, name]() {
                Gtk::Widget *child = get_child_by_name(name);
                if (child)
                    set_visible_child(*child);
                else
                    g_warning("No child found in stack_categories with property \"name\": %s", name.c_str());
            }
        );
    }
}
