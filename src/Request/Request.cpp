#include <string>

#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>
#include <nlohmann/json.hpp>
#include "nlohmann/json_fwd.hpp"

#include "Logger.hpp"
#include "Request.hpp"

Connexion::Connexion(std::string baseURL) {
    URL = baseURL;

    std::ifstream file(".env");
    if (!file.is_open())
        throw std::runtime_error(".env file not found");
    std::string line;
    while (std::getline(file, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);
        if (!value.empty() && value.front() == '"' && value.back() == '"')
            value = value.substr(1, value.size() - 2);
        setenv(key.c_str(), value.c_str(), 1);
    }
    bearer = std::getenv("BEARER");
}


std::optional<nlohmann::json> Connexion::searchFilmByName(std::string name) {
    for (size_t i = 0; i < name.size(); i++)
        if (name[i] == ' ')
            name[i] = ' ';
    auto response = cpr::Get(
        cpr::Url{URL + "/search/movie?query=" + name},
        cpr::Header{
            {"Authorization", "Bearer " + bearer},
            {"Accept", "application/json"}
        }
    );
    if (response.error) {
        LOG_PERROR("Request error: {}", response.error.message);
        return std::nullopt;
    }
    if (response.status_code != 200) {
        LOG_PERROR("HTTP error: {}", response.status_code);
        LOG_PERROR("Response text: {}", response.text);
        return std::nullopt;
    }
    return nlohmann::json::parse(response.text);
}

std::optional<nlohmann::json> Connexion::searchMusicByName(std::string name, std::string author) {
    auto encodedNameCpr = cpr::util::urlEncode(name);
    std::string encodedName(encodedNameCpr.begin(), encodedNameCpr.end());
    auto encodedAuthorCpr = cpr::util::urlEncode(author);
    std::string encodedAuthor(encodedAuthorCpr.begin(), encodedAuthorCpr.end());
    auto response = cpr::Get(cpr::Url{URL + "/search.php?s=" + encodedAuthor + "&t=" + encodedName});

    if (response.error.code != cpr::ErrorCode::OK) {
        LOG_PERROR("Request error: {}", response.error.message);
        return std::nullopt;
    }
    if (response.status_code != 200) {
        LOG_PERROR("HTTP error: {}", response.status_code);
        return std::nullopt;
    }
    if (response.text.empty()) {
        LOG_ERROR("Empty response body.");
        return std::nullopt;
    }
    try {
        auto json = nlohmann::json::parse(response.text);
        auto artist = json["artists"][0];
        if (artist.contains("strArtist") == false || artist["strArtist"].empty() == true)
            throw std::runtime_error("No track found.");
        return artist;
    } catch (const std::exception& e) {
        LOG_PERROR("JSON parse or validation error: {}", e.what());
        return std::nullopt;
    }
}
