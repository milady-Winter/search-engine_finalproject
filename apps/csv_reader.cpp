#include "csv_reader.hpp"
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

std::vector<Document> CsvReader::read(const std::filesystem::path& path) const {
    std::ifstream inp(path);
    if (!inp) throw ReadError("cannot open the file " + path.string());
    std::vector<Document> res;
    std::string l;
    if (!std::getline(inp, l))  throw ReadError("empty CSV file " + path.string());
    if (!l.empty() && l.back() == '\r') l.pop_back();

    int tid = -1, cid = -1;
    int klcom = 0;
    bool ink = 0;
    std::string col;
    for (auto x : l) {
        if (x == '"') {
            ink = !ink;
            continue;
        }
        if (x == ',' && !ink) {
            if (col == "title")
                tid = klcom;
            if (col == "content")
                cid = klcom;
            col.clear();
            klcom += 1;
            continue;
        }
        col += x;
    }
    if (col == "title") tid = klcom;
    if (col == "content")   cid = klcom;
    if (tid== -1 || cid == -1)  throw ReadError("no 'title' or 'content' column in " + path.string());

    while (std::getline(inp, l)) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        if (l.empty()) continue;

        klcom = 0;
        ink = 0;
        std::string name;
        std::string cont;
        for (auto x : l) {
            if (x == '"') {
                ink = !ink;
                continue;
            }
            if (x == ',' && !ink) {
                klcom += 1;
                continue;
            }
            if (klcom == tid) name += x;
            else 
                if (klcom == cid) cont += x;
        }
        if (klcom < std::max(tid, cid)) throw ReadError("not enough columns in " + path.string());
        res.emplace_back(Document{path, std::move(name), std::move(cont)});
    }
    return res;
}