#include <array>

#include "StackCategories.hpp"
#include "ButtonCategory.hpp"

// #pragma GCC diagnostic push
// #pragma GCC diagnostic ignored "-Winline"

void StackCategories::init() {
    std::array<ButtonCategory *, 5> _categoryButtons = {
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_system", this, "stack_page_system"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_movies",   this, "stack_page_movies"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_series",   this, "stack_page_series"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_musics",   this, "stack_page_musics"),
        _builder->get_widget_derived<ButtonCategory>(_builder, "button_images",   this, "stack_page_images")
    };

    for (size_t i = 0; i < _categoryButtons.size(); ++i)
        g_assert(_categoryButtons[i]);
}
//#pragma GCC diagnostic pop
