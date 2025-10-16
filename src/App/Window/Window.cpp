#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/eventcontrollerkey.h>
#pragma GCC diagnostic pop
#include <glibmm.h>

#include "StackCategories/StackCategories.hpp"
#include "Window.hpp"

bool Window::on_close_request() {
    _player.reset();
    _app->quit();
    return false;
}

void Window::init() {
    _player = std::make_unique<VideoPlayer>(_builder, _app);


    _paned = _builder->get_object<Gtk::Paned>("paned_main");
    g_assert(_paned);

    StackCategories *stackCategories =
        _builder->get_widget_derived<StackCategories>(_builder, "stack_categories");
    g_assert(stackCategories);
    stackCategories->init();

    // Key press handler
    Glib::RefPtr<Gtk::EventControllerKey> controller = Gtk::EventControllerKey::create();
    controller->signal_key_pressed().connect(
        [this](guint keyval, guint, Gdk::ModifierType) {
            if (keyval == GDK_KEY_Escape && !is_animating) {
                if (is_overlay_visible)
                    animate_slide_fade_out();
                else
                    animate_slide_fade_in();
                return true;
            }
            return false;
        },
        false
    );
    add_controller(controller);

    show();
    _player->play();
}

void Window::animate_slide_fade_out() {
    is_animating = true;
    int step = 0;
    const int total_steps = 40;
    const int max_offset = 400;

    Glib::signal_timeout().connect(
        [this, step, total_steps, max_offset]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = 1 - std::pow(1 - t, 3);

            _paned->set_margin_start(static_cast<int>(ease * max_offset));
            _paned->set_opacity(1.0 - ease);

            step++;
            if (step > total_steps) {
                _paned->hide();
                _paned->set_margin_start(0);
                _paned->set_opacity(0.0);
                is_overlay_visible = false;
                is_animating = false;
                return false;
            }
            return true;
        },
        16);
}

void Window::animate_slide_fade_in() {
    is_animating = true;
    _paned->set_margin_start(400);
    _paned->set_opacity(0.0);
    _paned->show();

    int step = 0;
    const int total_steps = 40;
    const int max_offset = 400;

    Glib::signal_timeout().connect(
        [this, step, total_steps, max_offset]() mutable -> bool {
            double t = static_cast<double>(step) / total_steps;
            double ease = 1 - std::pow(1 - t, 3);

            // Reverse direction (move left)
            _paned->set_margin_start(max_offset - static_cast<int>(ease * max_offset));
            _paned->set_opacity(ease);

            step++;
            if (step > total_steps) {
                _paned->set_margin_start(0);
                _paned->set_opacity(1.0);
                is_overlay_visible = true;
                is_animating = false;
                return false;
            }
            return true;
        },
        16);
}
