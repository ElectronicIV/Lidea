#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wundef"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#include "sqlite_orm/sqlite_orm.h"
#pragma GCC diagnostic pop

using namespace sqlite_orm;

namespace sqlite_orm {
    template <>
    struct type_printer<std::vector<unsigned char>> {
        static constexpr const char *print() { return "BLOB"; }
    };
}

struct User {
    int id;
    std::string name;
    std::string password;
    std::string languages;
    std::string PATH;
};

struct Media {
    int id;
    std::string name;
    std::string description;
    std::string uri;
    bool isLocal;
    size_t size;
    bool isAdult;
    std::string date;
    int view_count;
};

struct Video {
    int id;
    std::string name;
    std::string description;
    std::string uri;
    bool isLocal;
    size_t size;
    bool isAdult;
    std::string date;
    int view_count;
    std::string languages;
    std::string genre;
    bool subtitles;
    std::string duration;
    std::string preview;

};

struct Image {
    int id;
    std::string name;
    std::string description;
    std::string uri;
    bool isLocal;
    size_t size;
    bool isAdult;
    std::string date;
    int view_count;
};

struct Audio {
    int id;
    std::string name;
    std::string description;
    std::string uri;
    bool isLocal;
    size_t size;
    bool isAdult;
    std::string date;
    int view_count;
    std::string languages;
    std::string genre;
    std::string duration;
};

inline auto initStorage(const std::string &path) {
    return make_storage(path,
        make_table("users",
            make_column("id", &User::id, primary_key().autoincrement()),
            make_column("name", &User::name),
            make_column("password", &User::password),
            make_column("languages", &User::languages),
            make_column("path", &User::PATH)
        ),
        make_table("videos",
            make_column("id", &Video::id, primary_key().autoincrement()),
            make_column("name", &Video::name),
            make_column("description", &Video::description),
            make_column("uri", &Video::uri),
            make_column("is_local", &Video::isLocal),
            make_column("size", &Video::size),
            make_column("is_adult", &Video::isAdult),
            make_column("date", &Video::date),
            make_column("view_count", &Video::view_count),
            make_column("languages", &Video::languages),
            make_column("genre", &Video::genre),
            make_column("subtitles", &Video::subtitles),
            make_column("duration", &Video::duration),
            make_column("preview", &Video::preview)
        ),
        make_table("images",
            make_column("id", &Image::id, primary_key().autoincrement()),
            make_column("name", &Image::name),
            make_column("description", &Image::description),
            make_column("uri", &Image::uri),
            make_column("is_local", &Image::isLocal),
            make_column("size", &Image::size),
            make_column("is_adult", &Image::isAdult),
            make_column("date", &Image::date),
            make_column("view_count", &Image::view_count)
        ),
        make_table("audio",
            make_column("id", &Audio::id, primary_key().autoincrement()),
            make_column("name", &Audio::name),
            make_column("description", &Audio::description),
            make_column("uri", &Audio::uri),
            make_column("is_local", &Audio::isLocal),
            make_column("size", &Audio::size),
            make_column("is_adult", &Audio::isAdult),
            make_column("date", &Audio::date),
            make_column("view_count", &Audio::view_count),
            make_column("languages", &Audio::languages),
            make_column("genre", &Audio::genre),
            make_column("duration", &Audio::duration)
        )
    );
}

class Database {
    public:
        Database(std::string file);
        ~Database();

        void InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);

        void InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);

        void InsertImage(Image);
        void DeleteImage(Image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int);
        void UpdateImage(Image &);

        void InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);
    private:
        std::string filename;
        decltype(initStorage("")) db;
};

class DbUser {
    public:
        DbUser(std::string file,
            std::shared_ptr<decltype(initStorage(file))>);
        ~DbUser();

        void InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);
    private:
        std::string filename;
        std::shared_ptr<decltype(initStorage(""))> db;

};