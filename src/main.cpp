#include <exception>
#include <gst/gst.h>
#include <iostream>
#include <thread>

#include "App/App.hpp"
#include "CRUD/database.hpp"

int main (int argc, char **argv) {
        try {
        gst_init (&argc, &argv);

        Glib::RefPtr<App> app = App::create();
        Database db("app.db");
        std::jthread test([&](){
            try {
                int j = db.video.InsertVideoFromName("Shrek");
                int i = db.audio.InsertAudio("Castle of Glass");
                std::cout << db.video.SelectOneVideo(j).description << "\n";
                std::cout << db.audio.SelectOneAudio(i).description << "\n";
            } catch(std::exception e) {
                std::cerr << e.what() << "\n";
            }
        });
        int status = app->run(argc, argv);

        gst_deinit();
        return status;
    } catch(std::exception e) {
        std::cerr << e.what() << "\n";
        return -1;
    }
}
