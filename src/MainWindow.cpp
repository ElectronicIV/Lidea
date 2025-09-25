#include "MainWindow.hpp"

MainWindow::MainWindow() {
    window.set_default_size(640, 480);
    window.signal_hide().connect(sigc::mem_fun(*this, &MainWindow::on_hide));

    // Controls
    play_button.signal_clicked().connect( sigc::mem_fun(*this, &MainWindow::on_play));
    pause_button.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::on_pause));
    stop_button.signal_clicked().connect( sigc::mem_fun(*this, &MainWindow::on_stop));

    slider.set_range(0, 100);
    slider.set_draw_value(false);
    slider.set_digits(0);
    video_player.set_slider(&slider);
    video_player.connect_slider();

    streams_list.set_editable(false);
    video_player.set_streams_list(&streams_list);

    controls.pack_start(play_button,  Gtk::PACK_SHRINK);
    controls.pack_start(pause_button, Gtk::PACK_SHRINK);
    controls.pack_start(stop_button,  Gtk::PACK_SHRINK);
    controls.pack_start(slider,       Gtk::PACK_EXPAND_WIDGET);

    // Video sink
    if (video_player.get_sink_widget_raw()) {
        try {
            Gtk::Widget *wrapped = Glib::wrap(GTK_WIDGET(video_player.get_sink_widget_raw()));
            main_hbox.pack_start(*wrapped, Gtk::PACK_EXPAND_WIDGET);
        } catch (...) {
            Gtk::Label placeholder("Video sink widget unavailable");
            main_hbox.pack_start(placeholder, Gtk::PACK_EXPAND_WIDGET);
        }
    } else {
        Gtk::Label placeholder("Video sink widget unavailable");
        main_hbox.pack_start(placeholder, Gtk::PACK_EXPAND_WIDGET);
    }

    main_hbox.pack_start(streams_list, Gtk::PACK_SHRINK);
    main_box.pack_start( main_hbox,    Gtk::PACK_EXPAND_WIDGET);
    main_box.pack_start( controls,     Gtk::PACK_SHRINK);
    window.add(main_box);
    window.show_all();

    if (!video_player.start())
        throw std::runtime_error("Failed to start video player");

    // Periodic UI refresh
    Glib::signal_timeout().connect(
        sigc::mem_fun(video_player, &VideoPlayer::refresh_ui),
        1000);
}

MainWindow::~MainWindow() = default;
