#include "document_reader.hpp"
#include <functional>
#include <map>
#include <memory>
#include <string>

class ReaderRegistry{
    using Factory = std::function<std::unique_ptr<DocumentReader>()>;
    std::map<std::string, Factory> formats;
public:
    ReaderRegistry() = default;
    void add(std::string s, Factory f);
};