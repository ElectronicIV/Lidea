#pragma once

#include <memory>
#include <nlohmann/json.hpp>
#include <optional>

class APIClient {
    private:
        APIClient() = default;
    public:
        ~APIClient() = default;

        static std::shared_ptr<APIClient> create();

        std::optional<nlohmann::json> searchFilmByName(const std::string &name);
        std::optional<nlohmann::json> searchMusicByName(const std::string &name, const std::string &author);
        static std::optional<std::string> getYtUrl(const std::string &url);
    private:
        const std::string url_video = "https://api.themoviedb.org/3";
        const std::string url_audio = "https://www.theaudiodb.com/api/v1/json/2";
        std::string bearer;

};
