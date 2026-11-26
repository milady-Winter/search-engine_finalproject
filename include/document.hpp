#pragma once
#include <filesystem>
#include <string>

struct Document {
    std::filesystem::path source;
    std::string title;
    std::string content;
};