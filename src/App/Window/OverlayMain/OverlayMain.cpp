#include <iostream>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/entry.h>
#include <gtkmm/eventcontrollerkey.h>
#pragma GCC diagnostic pop
#include <glibmm.h>

#include "OverlayMain.hpp"
#include "ListCategory.hpp"

OverlayMain::OverlayMain(
    const Glib::RefPtr<Gtk::Builder>& builder,
    Gtk::ApplicationWindow *window,
    std::shared_ptr<VideoPlayer> video_player):
    _builder(builder),
    _window(window),
    _video_player(video_player) {
    _box_main = _builder->get_object<Gtk::Box>("box_main");
    g_assert(_box_main);

    _box_cat = _builder->get_object<Gtk::Box>("box_categories");
    g_assert(_box_cat);

    _stack_cat = _builder->get_widget_derived<StackCategories>(_builder, "stack_categories");
    g_assert(_stack_cat);
    _stack_cat->init();

    _video_control_bar = _builder->get_object<Gtk::Box>("video_control_bar");
    g_assert(_video_control_bar);
    _video_control_bar->hide();
    _video_control_bar->set_opacity(0.0);

    std::string home_path = std::getenv("HOME");
    _category_movies = std::make_unique<ListCategory>(
        _builder,
        "list_movies",
        [this](const std::string& uri) {
            std::cerr << "Playing movie: " << uri << std::endl;
            _video_player->stop();
            _video_player->set_uri(uri);
            _video_player->play();
            ui_hide();
        }
    );
    _category_movies->populate_files(home_path + "/Videos");

    Glib::RefPtr<Gtk::Button> button_system_profiles_path_update = _builder->get_object<Gtk::Button>("button_system_profiles_path_update");
    g_assert(button_system_profiles_path_update);
    Glib::RefPtr<Gtk::Entry> system_profiles_path = _builder->get_object<Gtk::Entry>("system_profiles_path");
    g_assert(system_profiles_path);

    button_system_profiles_path_update->signal_clicked().connect(
        [this, system_profiles_path]() {
            const std::string path = system_profiles_path->get_text();
            if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) {
                std::cerr << "Invalid path: " << path << std::endl;
                return;
            }
            _category_movies->populate_files(std::filesystem::absolute(path).string());
        }
    );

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
    _box_main->hide();
    _box_main->set_opacity(0.0);
    _box_cat->set_margin_start(-_box_cat->get_width());
    _box_cat->set_margin_end(_box_cat->get_width());
    _stack_cat->set_margin_start(_stack_cat->get_width());
    _stack_cat->set_margin_end(-_stack_cat->get_width());
    is_overlay_visible = false;
    _video_control_bar->show();
    _video_control_bar->set_opacity(1.0);
    // _video_player->activate_buttons();
}

void OverlayMain::ui_full_show() {
    _box_main->show();
    _box_main->set_opacity(1.0);
    _box_cat->set_margin_start(0);
    _box_cat->set_margin_end(0);
    _stack_cat->set_margin_start(0);
    _stack_cat->set_margin_end(0);
    is_overlay_visible = true;
    _video_control_bar->hide();
    _video_control_bar->set_opacity(0.0);
    //_video_player->deactivate_buttons();
}

void OverlayMain::ui_hide() {
    int step = 0;
    const int total_steps = 30; // 0.5 seconds

    _video_control_bar->show();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = t < 0.5
                ? 4 * t * t * t
                : 1 - std::pow(-2 * t + 2, 3) / 2;

            // slide box left
            _box_cat->set_margin_start(-ease * _box_cat->get_width());
            _box_cat->set_margin_end(ease * _box_cat->get_width());
            // slide stack right
            _stack_cat->set_margin_start(ease * _stack_cat->get_width());
            _stack_cat->set_margin_end(-ease * _stack_cat->get_width());
            // video control fade in
            _video_control_bar->set_opacity(ease);
            // fade out
            _box_main->set_opacity(1.0 - ease);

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
    _box_main->show();

    is_animating = true;
    ui_animation_conn = Glib::signal_timeout().connect(
        [this, step]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = t < 0.5
                ? 4 * t * t * t
                : 1 - std::pow(-2 * t + 2, 3) / 2;

            // slide box right
            _box_cat->set_margin_start(-_box_cat->get_width() + ease * _box_cat->get_width());
            _box_cat->set_margin_end(_box_cat->get_width() - ease * _box_cat->get_width());
            // slide stack left
            _stack_cat->set_margin_start(_stack_cat->get_width() - ease * _stack_cat->get_width());
            _stack_cat->set_margin_end(-_stack_cat->get_width() + ease * _stack_cat->get_width());
            // video control fade out
            _video_control_bar->set_opacity(1.0 - ease);
            // fade in
            _box_main->set_opacity(ease);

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
