#pragma once

#include <string>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Winline"
#pragma GCC diagnostic ignored "-Wunused-but-set-parameter"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#pragma GCC diagnostic ignored "-Wundef"
#include "sqlite_orm/sqlite_orm.h"
#pragma GCC diagnostic pop

using namespace sqlite_orm;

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
    std::string genres;
    std::string duration;

    __attribute__((noinline)) ~Audio() = default;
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

    __attribute__((noinline)) ~Image() = default;
};

struct Languages {
    int id;
    std::string name;

    __attribute__((noinline)) ~Languages() = default;
};

struct Category {
    int id;
    std::string name;
    std::string icon;
    bool isLocal;
    std::string uri;

    __attribute__((noinline)) ~Category() = default;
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
    std::string genres;
    bool subtitles;
    std::string duration;
    std::vector<char> preview;

    __attribute__((noinline)) ~Video() = default;
};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winline"
inline auto initStorage(const std::string &path) {
    return make_storage(path,
        make_table("languages",
            make_column("id", &Languages::id, primary_key().autoincrement()),
            make_column("name", &Languages::name)
        ),
        make_table("categories",
            make_column("id", &Category::id, primary_key().autoincrement()),
            make_column("name", &Category::name),
            make_column("icon", &Category::icon),
            make_column("is_local", &Category::isLocal),
            make_column("uri", &Category::uri)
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
            make_column("genres", &Video::genres),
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
            make_column("genres", &Audio::genres),
            make_column("duration", &Audio::duration)
        )
    );
}
#pragma GCC diagnostic pop

extern std::unique_ptr<decltype(initStorage(""))> DB;
