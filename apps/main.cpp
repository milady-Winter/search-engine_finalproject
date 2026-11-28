#include"document.hpp"
#include"document_reader.hpp"
#include"reader_registry.hpp"
#include<vector>
#include<string>

int main(int argc, char* argv[]) {
    std::vector<std::filesystem::path>vp;
    std::string q;
    std::string ks = "1000000000";
    for(std::size_t i=2; i<argc;++i){
        if(argv[i] == "--query") {
            q = vp[i+1];
            ks = vp[i+3];
            break;
        }
        vp.push_back(argv[i]);
    }
    ReaderRegistry all_types;
    std::vector<Document>alldoc;
    for(int i=0;i<vp.size();++i){
        auto reader = all_types.create(vp[i]);
        std::vector<Document>filedoc = reader->read(vp[i]);
        alldoc.insert(alldoc.end(), filedoc.begin(), filedoc.end());
    }
}