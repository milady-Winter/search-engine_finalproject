#include"document.hpp"
#include"document_reader.hpp"
#include"reader_registry.hpp"
#include<vector>
#include<string>
#include<iostream>

bool parse_arguments(int argc, char* argv[], 
    std::vector<std::filesystem::path>&vp, std::string& q, std::string& ks, int& k) {
    for(int i=1; i<argc;++i){
        std::string arg = argv[i];
        if(arg == "--query" && i+1<argc) {
            q = argv[i+1];
            i+=1;
            continue;
        }
        if(arg == "--top" && i+1<argc) {
            ks = argv[i+1];
            i+=1;
            continue;
        }
        if(arg == "--docs"){
            i++;
            while(i<argc){
                std::string dname = argv[i];
                if(dname.size() >= 2 && dname[0] == '-' && dname[1] == '-') {
                    i--;
                    break;
                }
                vp.push_back(dname);
                i++;
            }
        }
        else {
            std::cerr << "error: unknown or incomplete argument " << arg << '\n';
            return 1;
        }
    }
    if(vp.size() == 0) {
        std::cerr << "error: no documents" << '\n';
        return 1;
    }
    if (q == "") {
        std::cerr << "empty query" << '\n';
        return 1;
    }
    std::size_t klread = 0;
    try { k = std::stoi(ks, &klread); } 
    catch (const std::exception&) {
        std::cerr << "wrong argument k" << '\n';
        return 1;
    }
    if(klread != ks.size() || k <= 0){
        std::cerr << "wrong argument k" << '\n';
        return 1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    std::vector<std::filesystem::path>vp;
    std::string q;
    std::string ks = "0";
    int k = 0;
    bool err = parse_arguments(argc, argv, vp, q, ks, k);
    if(err) return 1;
    ReaderRegistry all_types;
    std::vector<Document>alldoc;
    for(std::size_t i=0;i<vp.size();++i){
        auto reader = all_types.create(vp[i]);
        std::vector<Document>filedoc = reader->read(vp[i]);
        alldoc.insert(alldoc.end(), filedoc.begin(), filedoc.end());
    }
}