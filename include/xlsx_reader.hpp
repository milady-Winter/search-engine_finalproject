#include "document_reader.hpp"

class XlsxReader : public DocumentReader {
    std::vector<Document> read(const std::filesystem::path& path) const;
};