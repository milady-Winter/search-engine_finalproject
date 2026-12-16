#include"query.hpp"
#include"tokenizer.hpp"
#include <rapidfuzz/distance/Levenshtein.hpp>
#include<cstdint>

Query::Query(const std::string& user_q, const std::map<std::string, int>& vocab) {
    Tokenizer t;
    std::map<std::string, int> toks = t.divide(user_q);
    q = user_q;
    std::size_t maxdist = 2;
    for(const auto& [tok, _]: toks){
        if(vocab.find(tok) != vocab.end()){
            qtokens.insert(tok);
            continue;
        }
        std::size_t close_freq = -1, close_dis = 5;
        std::string close_word = "";
        for(const auto& [word,kl] : vocab){
            std::int32_t d =
                rapidfuzz::levenshtein_distance(tok, word, {1, 1, 1}, maxdist);
            if(d<close_dis || (d==close_dis && kl > close_freq)) {
                close_word = word;
                close_dis = d;
                close_freq = kl;
            }
        }
        if(close_dis > 2){
            extra.push_back(tok);
            continue;
        }
        corrected.insert({tok, close_word});
        qtokens.insert(close_word);
    }
}