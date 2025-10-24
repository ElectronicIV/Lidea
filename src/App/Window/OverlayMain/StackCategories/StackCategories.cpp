#include <array>

#include "StackCategories.hpp"
#include "ButtonCategory.hpp"

void StackCategories::init() {
    Gtk::Stack *stack_system = _builder->get_widget<Gtk::Stack>("stack_system");
    std::array<ButtonCategory *, 7> _categoryButtons = {
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_movies", this, "stack_page_movies"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_series", this, "stack_page_series"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_musics", this, "stack_page_musics"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_images", this, "stack_page_images"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_system", this, "stack_page_system"),

        _builder->get_widget_derived<ButtonCategory>(_builder, "button_system_profiles",      stack_system, "stack_page_system_profiles"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_system_profiles_back", stack_system, "stack_page_system_main")
    };

    for (const ButtonCategory *b: _categoryButtons)
        g_assert(b);
}
//#pragma GCC diagnostic pop
