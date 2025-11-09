#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/frame.h>
#pragma GCC diagnostic pop

#include "StackCategories.hpp"
#include "../OverlayMain.hpp"
#include "../../Window.hpp"
#include "ListFiles.hpp"
#include "StackSystem/StackSystem.hpp"
#include "Logger.hpp"

void StackCategories::init() {
    StackSystem *stack_system = _builder->get_widget_derived<StackSystem>(_builder, "stack_system", this);
    g_assert(stack_system);
    stack_system->init();
}

void StackCategories::add_category_page(const Category &data) {
    Gtk::Frame *frame = Gtk::make_managed<Gtk::Frame>(data.name);

    Glib::RefPtr<Gtk::StackPage> p = this->add(*frame, std::format("stack_category_{}", data.id));

    ListFile *category = Gtk::make_managed<ListFile>(
        this,
        [this](const std::string& uri) {
            LOG_PINFO("Playing media: {}", uri);
            _window->get_video_player()->stop();
            if (!_window->get_video_player()->set_uri(uri)) {
                LOG_PERROR("Failed to set URI: {}", uri);
                return;
            }
            _window->get_video_player()->play();
            _overlay_main->ui_hide();
        },
        data
    );
    frame->set_child(*category);
    category->init();

    Glib::RefPtr<Gtk::Button> button_system_profiles_path_update = _builder->get_object<Gtk::Button>("button_system_profiles_path_update");
    g_assert(button_system_profiles_path_update);
    Glib::RefPtr<Gtk::Entry> system_profiles_path = _builder->get_object<Gtk::Entry>("system_profiles_path");
    g_assert(system_profiles_path);

    button_system_profiles_path_update->signal_clicked().connect(
        [category, system_profiles_path]() {
            const std::string path = system_profiles_path->get_text();
            category->populate_files(std::filesystem::absolute(path).string());
        }
    );
}
