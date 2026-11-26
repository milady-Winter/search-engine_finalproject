#include "json_reader.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

std::vector<Document> JsonReader::read(const std::filesystem::path& path) const{
    std::ifstream in(path);
    if(!in) throw ReadError("cannot open file: " + path.string());
    nlohmann::json j;
    try {
        j = nlohmann::json::parse(in);
    } catch(const nlohmann::json::parse_error& e) {
        throw ReadError("invalid JSON in " + path.string() + ": " + e.what());
    }
    if(!j.is_array()) throw ReadError("not array in " + path.string());
    std::vector<Document> res;
    for(const auto& x : j) {
        if(!x.is_object() || !x.contains("title") || !x.contains("content")
           || !x.at("title").is_string() || !x.at("content").is_string())
            throw ReadError("title and content are not in " + path.string());
        res.emplace_back(Document{path, x.at("title").get<std::string>(),
                                        x.at("content").get<std::string>()});
    }
    return res;
}