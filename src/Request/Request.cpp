#include <optional>
#include <string>

#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>
#include <nlohmann/json.hpp>
#include "cpr/secure_string.h"
#include "nlohmann/json_fwd.hpp"

#include "Logger.hpp"
#include "Request.hpp"

APIClient::APIClient(const std::string &baseURL) {
    URL = baseURL;

    std::ifstream file("conf.json");
    file.open("config.json");
    if (!file.is_open()) {
        LOG_ERROR("No configuration file.");
        return;
    }
    auto json = nlohmann::json::parse(file);
    bearer = json["BEARER"];
}

std::optional<nlohmann::json> APIClient::searchFilmByName(const std::string &name) {
    auto response = cpr::Get(
        cpr::Url{URL + "/search/movie?query=" + name},
        cpr::Header{
            {"Authorization", "Bearer " + bearer},
            {"Accept", "application/json"}
        }
    );
    if (response.error) {
        LOG_ERROR("Request error: {}", response.error.message);
        return std::nullopt;
    }
    if (response.status_code != 200) {
        LOG_ERROR("HTTP error: {}", response.status_code);
        LOG_ERROR("Response text: {}", response.text);
        return std::nullopt;
    }
    return nlohmann::json::parse(response.text);
}

std::optional<nlohmann::json> APIClient::searchMusicByName(const std::string &name, const std::string &author) {
    cpr::util::SecureString newName   = cpr::util::urlEncode(name);
    cpr::util::SecureString newAuthor = cpr::util::urlEncode(author);
    cpr::Response response = cpr::Get(cpr::Url{ std::format("{}/search.php?s={}&t={}", URL, newAuthor, newName) });

    if (response.error.code != cpr::ErrorCode::OK) {
        LOG_ERROR("Request error: {}", response.error.message);
        return std::nullopt;
    } if (response.status_code != 200) {
        LOG_ERROR("HTTP error: {}", response.status_code);
        return std::nullopt;
    } if (response.text.empty()) {
        LOG_ERROR("Empty response body.");
        return std::nullopt;
    }
    try {
        auto json = nlohmann::json::parse(response.text);
        auto artist = json["artists"][0];
        if (!artist.contains("strArtist") || artist["strArtist"].empty()) {
            LOG_ERROR("No track found.");
            return std::nullopt;
        }
        return artist;
    } catch (const std::exception& e) {
        LOG_ERROR("JSON parse or validation error: {}", e.what());
        return std::nullopt;
    }
}

std::optional<std::string> APIClient::get_yt_url(const std::string &url) {
    const std::string_view opts = "best[ext=mp4][height<=1080][fps<=60][protocol=https]";
    std::string cmd = std::format("yt-dlp -f '{}' -g '{}'", opts, url);
    std::array<char, 4096> buffer{};
    std::string output;

    std::unique_ptr<FILE, int(*)(FILE*)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe)
        return std::nullopt;

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
        output += buffer.data();

    if (output.empty())
        return std::nullopt;

    // Trim newline characters
    output.erase(output.find_last_not_of("\r\n") + 1);
    return output;
}
