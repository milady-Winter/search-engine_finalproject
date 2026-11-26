#include "document_reader.hpp"

class CsvReader : public DocumentReader {
    std::vector<Document> read(const std::filesystem::path& path) const;
};