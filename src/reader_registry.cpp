#include"reader_registry.hpp"
#include"csv_reader.hpp"
#include"json_reader.hpp"
#include"xlsx_reader.hpp"
#include<string>

ReaderRegistry::ReaderRegistry(){
    formats = {
        {".json", [] { return std::make_unique<JsonReader>(); }},
        {".csv", [] { return std::make_unique<CsvReader>(); }},
        {".xlsx", [] { return std::make_unique<XlsxReader>(); }}};
}

void ReaderRegistry::add(const std::string& s, Factory f) { formats.insert({s, f}); }

static void tol(std::string& s){
    for(auto& x: s){
        if('A' <= x && x <= 'Z') x -= ('A' - 'a');
    }
}
std::unique_ptr<DocumentReader> ReaderRegistry::create(const std::filesystem::path& path) const{
    std::string type = path.extension().string();
    tol(type);
    auto it = formats.find(type);
    if (it != formats.end()) return it->second();
    throw ReadError("not supported extension:" + type + " in " + path.string());
    
}