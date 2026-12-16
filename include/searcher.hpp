#pragma once
#include"document.hpp"
#include"query.hpp"
#include<vector>
#include<map>
#include<string>
#include<cstdint>

class SearchResult{
public:
    const Document& d;
    std::map<std::string, std::int32_t> kls;
    std::int32_t smin, smtok;
};

class Searcher{
private:
    std::int64_t relevance(const Document& d, const Query& q); //релевантность каждого документа
public:
    std::vector<SearchResult> top_relevant(const std::vector<Document>& docs, const Query& q, std::int32_t k) const;
};