#include"reader_registry.hpp"
#include"csv_reader.hpp"
#include"json_reader.hpp"
#include"xlsx_reader.hpp"


ReaderRegistry::ReaderRegistry(){
    std::map<std::string, Factory> formats = {
        {".json", [] { return std::make_unique<JsonReader>(); }},
        {".csv", [] { return std::make_unique<CsvReader>(); }},
        {".xlxs", [] { return std::make_unique<XlsxReader>(); }}};
}

void ReaderRegistry::add(std::string s, Factory f) { formats.insert({s, f}); }