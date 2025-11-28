#pragma once

#include "nlohmann/json_fwd.hpp"
#include <optional>
#include <string>

class APIClient {
    public:
        APIClient(const std::string &baseURL);
        ~APIClient() = default;

        std::optional<nlohmann::json> searchFilmByName(const std::string &name);
        std::optional<nlohmann::json> searchMusicByName(const std::string &name, const std::string &author);
        static std::optional<std::string> get_yt_url(const std::string &url);
    private:
        std::string URL;
        std::string bearer;

};
