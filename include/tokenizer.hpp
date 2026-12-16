#include"document.hpp"
#include<map>
#include<string>

class Tokenizer{
public:
    std::map<std::string, int> divide(const std::string& d) const;
};