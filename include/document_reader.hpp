#pragma once
#include<filesystem>
#include<stdexcept>
#include<vector>
#include"document.hpp"

class ReadError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class DocumentReader {
public:
    virtual ~DocumentReader() = default;
    virtual std::vector<Document> read(const std::filesystem::path& path) const = 0;
};

