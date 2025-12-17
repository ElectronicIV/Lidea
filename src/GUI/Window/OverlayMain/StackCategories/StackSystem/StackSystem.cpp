#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>

#include "Globals.hpp"

#include "StackSystem.hpp"

/**
 * @brief init the stack system
 *
 */
void StackSystem::init() {
    _button_system = Builder::get_derived<Button>(
        "button_system",
        []() {
            STACK_CATEGORIES->set_visible_child("stack_page_system");
        }
    );

    _button_system_profiles = Builder::get_derived<Button>(
        "button_system_profiles",
        [this]() {
            set_visible_child("stack_page_system_profiles");
        }
    );

    _button_system_categories = Builder::get_derived<Button>(
        "button_system_categories",
        [this]() {
            set_visible_child("stack_page_system_categories");
        }
    );

    list_categories = Builder::get_derived<ListCategories>("list_system_categories");
}
