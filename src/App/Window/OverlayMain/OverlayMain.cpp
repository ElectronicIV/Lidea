#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/entry.h>
#include <gtkmm/eventcontrollerkey.h>
#pragma GCC diagnostic pop
#include <glibmm.h>

#include "Logger.hpp"

#include "OverlayMain.hpp"
#include "../Window.hpp"

void OverlayMain::init() {
    box_left = _builder->get_object<Gtk::Box>("box_left");
    LOG_ASSERT(box_left);

    Glib::RefPtr<Gtk::Button> button_quit = _builder->get_object<Gtk::Button>("button_quit");
    LOG_ASSERT(button_quit);
    button_quit->signal_clicked().connect(
        [this]() {
            _window->close();
        }
    );

    Glib::RefPtr<Gtk::Button> button_search = _builder->get_object<Gtk::Button>("button_search");
    LOG_ASSERT(button_search);
    button_search->signal_clicked().connect(
        [this]() {
            stack_cat->set_visible_child("stack_page_search");
        }
    );

    stack_cat = _builder->get_widget_derived<StackCategories>(_builder, "stack_categories", _window, this);
    LOG_ASSERT(stack_cat);
    stack_cat->init();
    stack_cat->populate();

    list_button_category = _builder->get_widget_derived<ListButtonCategory>(_builder, "list_button_categories", stack_cat);
    LOG_ASSERT(list_button_category);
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
    _window->add_controller(controller);
}

void OverlayMain::ui_full_hide() {
    hide();
    set_opacity(0.0);
    box_left->set_margin_start(-box_left->get_width());
    box_left->set_margin_end(box_left->get_width());
    stack_cat->set_margin_start(stack_cat->get_width());
    stack_cat->set_margin_end(-stack_cat->get_width());
    is_overlay_visible = false;
    _window->get_video_player()->show_ui();
    _window->get_video_player()->set_ui_opacity(1.0);
}

void OverlayMain::ui_full_show() {
    show();
    set_opacity(1.0);
    box_left->set_margin_start(0);
    box_left->set_margin_end(0);
    stack_cat->set_margin_start(0);
    stack_cat->set_margin_end(0);
    is_overlay_visible = true;
    _window->get_video_player()->hide_ui();
    _window->get_video_player()->set_ui_opacity(0.0);
}

void OverlayMain::ui_hide() {
    int step = 0;
    const int total_steps = 30; // 0.5 seconds

    _window->get_video_player()->show_ui();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = t < 0.5
                ? 4 * t * t * t
                : 1 - std::pow(-2 * t + 2, 3) / 2;

            // slide box left
            box_left->set_margin_start(-ease * box_left->get_width());
            box_left->set_margin_end(ease * box_left->get_width());
            // slide stack right
            stack_cat->set_margin_start(ease * stack_cat->get_width());
            stack_cat->set_margin_end(-ease * stack_cat->get_width());
            // video control fade in
            _window->get_video_player()->set_ui_opacity(ease);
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

void OverlayMain::ui_show() {
    int step = 0;
    const int total_steps = 30; // 0.5 seconds

    // ui is hidden
    show();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = t < 0.5
                ? 4 * t * t * t
                : 1 - std::pow(-2 * t + 2, 3) / 2;

            // slide box right
            box_left->set_margin_start(-box_left->get_width() + ease * box_left->get_width());
            box_left->set_margin_end(box_left->get_width() - ease * box_left->get_width());
            // slide stack left
            stack_cat->set_margin_start(stack_cat->get_width() - ease * stack_cat->get_width());
            stack_cat->set_margin_end(-stack_cat->get_width() + ease * stack_cat->get_width());
            // video control fade out
            _window->get_video_player()->set_ui_opacity(1.0 - ease);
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

void OverlayMain::play_media(const std::string& uri) {
    LOG_INFO("Playing media: {}", uri);
    _window->get_video_player()->stop();
    if (!_window->get_video_player()->set_uri(uri)) {
        LOG_ERROR("Failed to set URI: {}", uri);
        return;
    }
    _window->get_video_player()->play();
    ui_hide();
}
