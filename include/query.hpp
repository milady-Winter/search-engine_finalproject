#pragma once
#include<map>
#include<string>
#include<vector>
#include<set>

class Query{
public:
    std::string q;
    std::set<std::string>qtokens;
    std::map<std::string, std::string> corrected;
    std::vector<std::string>extra;
    explicit Query(const std::string& q, const std::map<std::string, int>& vocab);
};