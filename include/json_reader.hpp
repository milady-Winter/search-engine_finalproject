#include "document_reader.hpp"

class JsonReader: public DocumentReader{
    std::vector<Document> read(const std::filesystem::path& path) const;
};