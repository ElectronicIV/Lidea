#pragma once

#include "nlohmann/json_fwd.hpp"
#include <optional>
#include <string>

class APIClient {
    public:
        APIClient(std::string baseURL);
        ~APIClient() = default;

        std::optional<nlohmann::json> searchFilmByName(std::string name);
        std::optional<nlohmann::json> searchMusicByName(std::string name, std::string author);
        static std::optional<std::string> get_yt_url(std::string);
    private:
       std::string URL;
       std::string bearer;

};
