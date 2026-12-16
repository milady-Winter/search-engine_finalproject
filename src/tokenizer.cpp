#include"tokenizer.hpp"

std::map<std::string, int> Tokenizer::divide(const std::string& d) const{
    std::map<std::string, int> res;
    std::string word = "";
    for(auto x: d){
        if('A' <= x && x <= 'Z') x -= ('A' - 'a');
        if(x == '\'') continue;
        if(('a' <= x && x <= 'z') || ('0' <= x && x <= '9')) word += x;
        else {
            if(res.find(word) != res.end()) res[word] += 1;
            else {
                if(word != "") res.insert({word,1});
            }
            word = "";
        }
    }
    if (word != "") {
        if (res.find(word) != res.end())
            res[word] += 1;
        else {
            if (word != "")
                res.insert({word, 1});
        }
        word = "";
    }
    return res;
}