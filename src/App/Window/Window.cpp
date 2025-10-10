#include "StackCategories/StackCategories.hpp"
#include "Window.hpp"

bool Window::on_close_request() {
    _player.reset();
    _app->quit();
    return false;
}

void Window::init() {
    _player = std::make_unique<VideoPlayer>(_builder, _app);

    StackCategories *stackCategories =
        _builder->get_widget_derived<StackCategories>(_builder, "stack_categories");
    g_assert(stackCategories);
    stackCategories->init();

    show();
    _player->play();
}
