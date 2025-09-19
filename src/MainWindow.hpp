#include "VideoPlayer.hpp"

class MainWindow {
public:
    MainWindow(VideoPlayer &vp);

    ~MainWindow() {}

    void run(Glib::RefPtr<Gtk::Application> app) {
        app->run(window);
    }

private:
    VideoPlayer &video_player;
    Gtk::Window window;
    Gtk::Box main_box{Gtk::ORIENTATION_VERTICAL, 2};
    Gtk::Box main_hbox{Gtk::ORIENTATION_HORIZONTAL, 2};
    Gtk::Box controls{Gtk::ORIENTATION_HORIZONTAL, 2};
    Gtk::Button play_button{"Play"};
    Gtk::Button pause_button{"Pause"};
    Gtk::Button stop_button{"Stop"};
    Gtk::Scale slider{Gtk::ORIENTATION_HORIZONTAL};
    Gtk::TextView streams_list;

    void on_play()  { video_player.play(); }
    void on_pause() { video_player.pause(); }
    void on_stop()  { video_player.stop(); }
    void on_hide()  { video_player.stop(); }
};
