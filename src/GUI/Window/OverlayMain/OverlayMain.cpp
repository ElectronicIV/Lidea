#include <gtkmm/entry.h>
#include <gtkmm/eventcontrollerkey.h>

#include "Globals.hpp"
#include "Logger.hpp"

StackCategories *STACK_CATEGORIES;

/**
 * @brief init the overlay
 *
 */
void OverlayMain::init() {
    box_left = Builder::get_object<Gtk::Box>("box_left");

    Glib::RefPtr<Gtk::Button> button_quit = Builder::get_object<Gtk::Button>("button_quit");
    button_quit->signal_clicked().connect(
        []() {
            WINDOW->close();
        }
    );

    Glib::RefPtr<Gtk::Button> button_search = Builder::get_object<Gtk::Button>("button_search");
    button_search->signal_clicked().connect(
        []() {
            STACK_CATEGORIES->set_visible_child("stack_page_search");
        }
    );

    STACK_CATEGORIES = Builder::get_derived<StackCategories>("stack_categories");
    STACK_CATEGORIES->init();
    STACK_CATEGORIES->populate();

    list_button_category = Builder::get_derived<ListButtonCategory>("list_button_categories");
    list_button_category->init();
    list_button_category->populate();

    // Key press handler
    Glib::RefPtr<Gtk::EventControllerKey> controller = Gtk::EventControllerKey::create();
    controller->signal_key_pressed().connect(
        [this](guint keyval, guint, Gdk::ModifierType) {
            if (keyval == GDK_KEY_Escape && ui_animation_conn.empty()) {
                if (is_overlay_visible)
                    ui_hide();
                else
                    ui_show();
                return true;
            }
            return false;
        },
        false
    );
    WINDOW->add_controller(controller);
}

/**
 * @brief hide the ui beneath the overlay
 *
 */
void OverlayMain::ui_full_hide() {
    hide();
    set_opacity(0.0);
    box_left->set_margin_start(-box_left->get_width());
    box_left->set_margin_end(box_left->get_width());
    STACK_CATEGORIES->set_margin_start(STACK_CATEGORIES->get_width());
    STACK_CATEGORIES->set_margin_end(-STACK_CATEGORIES->get_width());
    is_overlay_visible = false;
    PLAYER.lock()->show_ui();
    PLAYER.lock()->set_ui_opacity(1.0);
}

/**
 * @brief show the ui without the overlay
 *
 */
void OverlayMain::ui_full_show() {
    show();
    set_opacity(1.0);
    box_left->set_margin_start(0);
    box_left->set_margin_end(0);
    STACK_CATEGORIES->set_margin_start(0);
    STACK_CATEGORIES->set_margin_end(0);
    is_overlay_visible = true;
    PLAYER.lock()->hide_ui();
    PLAYER.lock()->set_ui_opacity(0.0);
}

/**
 * @brief hide the overlay
 *
 */
void OverlayMain::ui_hide() {
    int step = 0;
    const int total_steps = 30; // 0.5 seconds

    PLAYER.lock()->show_ui();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double progress = static_cast<double>(step) / total_steps;
            double ease = progress < 0.5
                ? 4 * progress * progress * progress
                : 1 - (std::pow((-2 * progress) + 2, 3) / 2);

            // slide box left
            box_left->set_margin_start(-ease * box_left->get_width());
            box_left->set_margin_end(ease * box_left->get_width());
            // slide stack right
            STACK_CATEGORIES->set_margin_start(ease * STACK_CATEGORIES->get_width());
            STACK_CATEGORIES->set_margin_end(-ease * STACK_CATEGORIES->get_width());
            // video control fade in
            PLAYER.lock()->set_ui_opacity(ease);
            // fade out
            set_opacity(1.0 - ease);

            step++;
            if (step > total_steps) {
                ui_full_hide();
                is_animating = false;
                return false;
            }
            return true;
        },
        16); // 16ms = 60 FPS
}

/**
 * @brief show the overlay
 *
 */
void OverlayMain::ui_show() {
    int step = 0;
    const int total_steps = 30; // 0.5 seconds

    // ui is hidden
    show();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double progress = static_cast<double>(step) / total_steps;
            double ease = progress < 0.5
                ? 4 * progress * progress * progress
                : 1 - (std::pow((-2 * progress) + 2, 3) / 2);

            // slide box right
            box_left->set_margin_start(-box_left->get_width() + (ease * box_left->get_width()));
            box_left->set_margin_end(box_left->get_width() - (ease * box_left->get_width()));
            // slide stack left
            STACK_CATEGORIES->set_margin_start(STACK_CATEGORIES->get_width() - (ease * STACK_CATEGORIES->get_width()));
            STACK_CATEGORIES->set_margin_end(-STACK_CATEGORIES->get_width() + (ease * STACK_CATEGORIES->get_width()));
            // video control fade out
            PLAYER.lock()->set_ui_opacity(1.0 - ease);
            // fade in
            set_opacity(ease);

            step++;
            if (step > total_steps) {
                ui_full_show();
                is_animating = false;
                return false;
            }
            return true;
        },
        16); // 16ms = 60 FPS
}

/**
 * @brief play a media
 *
 * @param uri uri to the media
 */
void OverlayMain::play_media(const std::string& uri) {
    LOG_INFO("Playing media: {}", uri);
    PLAYER.lock()->stop();
    if (!PLAYER.lock()->set_uri(uri)) {
        LOG_ERROR("Failed to set URI: {}", uri);
        return;
    }
    PLAYER.lock()->play();
    ui_hide();
}
