#include <iostream>
#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>

#include <nlohmann/json.hpp>
#include <string>

#include "Request.hpp"
#include "nlohmann/json_fwd.hpp"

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


nlohmann::json Connexion::searchFilmByName(std::string name) {
    for (size_t i = 0; i < name.size(); i++)
        if (name[i] == ' ')
            name[i] = 20;
    auto response = cpr::Get(
        cpr::Url{URL + "/search/movie?query=" + name},
        cpr::Header{
            {"Authorization", "Bearer " + bearer},
            {"Accept", "application/json"}
        }
    );
    if (response.error) {
        std::cerr << "Request error: " << response.error.message << std::endl;
        return nlohmann::json();
    }
    if (response.status_code != 200) {
        std::cerr << "HTTP error: " << response.status_code << std::endl;
        std::cerr << "Response text: " << response.text << std::endl;
        return nlohmann::json();
    }
    return nlohmann::json::parse(response.text);
}

nlohmann::json Connexion::searchMusicByName(std::string name) {
    for (size_t i = 0; i < name.size(); i++)
        if (name[i] == ' ')
            name[i] = 20;
    auto response = cpr::Get(
        cpr::Url{URL + "/searchtrack.php?t=" + name});
    if (response.error) {
        std::cerr << "Request error: " << response.error.message << std::endl;
        return nlohmann::json();
    }
    if (response.status_code != 200) {
        std::cerr << "HTTP error: " << response.status_code << std::endl;
        std::cerr << "Response text: " << response.text << std::endl;
        return nlohmann::json();
    }
    return nlohmann::json::parse(response.text);
}