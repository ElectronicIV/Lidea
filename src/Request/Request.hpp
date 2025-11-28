#pragma once

#include "nlohmann/json_fwd.hpp"
#include <optional>
#include <string>

class APIClient {
    public:
        APIClient();
        ~APIClient() = default;

        std::optional<nlohmann::json> searchFilmByName(const std::string &name);
        std::optional<nlohmann::json> searchMusicByName(const std::string &name, const std::string &author);
        static std::optional<std::string> getYtUrl(const std::string &url);
    private:
        const std::string URLVideo = "https://api.themoviedb.org/3";
        const std::string URLAudio = "https://www.theaudiodb.com/api/v1/json/2";
        std::string bearer;

};
