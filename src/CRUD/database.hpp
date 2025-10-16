#include <memory>
#include <string>

#include "Media.hpp"
#include "src/CRUD/Audio.cpp"
#include "src/CRUD/Image.cpp"
#include "src/CRUD/User.cpp"
#include "src/CRUD/Video.cpp"

class Database {
    public:
        Database(std::string file);
        ~Database();
        DbAudio audio;
        DbImage image;
        DbUser user;
        DbVideo video;

    private:
        std::shared_ptr<decltype(initStorage(""))> db;
        std::string file;
};

std::shared_ptr<decltype(initStorage(""))> createDB(std::string file);
