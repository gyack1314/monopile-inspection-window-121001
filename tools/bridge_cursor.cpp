#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc,char** argv) {
    if (argc != 4) {
        std::cerr << "需要桥船回执文件、工况和到达时刻\n";
        return 2;
    }
    try {
        const double at=std::stod(argv[3]);
        std::ifstream source(argv[1]);
        std::string line;
        if (!std::getline(source,line) || !line.starts_with("case,issuer,join_id,revision,received_s")) {
            throw std::runtime_error("桥船记录格式无效");
        }
        std::cout << line << '\n';
        while (std::getline(source,line)) {
            auto first=line.find(',');
            if (first==std::string::npos) throw std::runtime_error("缺少工况");
            if (line.substr(0,first)!=argv[2]) continue;
            auto field=first;
            for(int i=0;i<3;++i) {
                field=line.find(',',field+1);
                if (field==std::string::npos) throw std::runtime_error("缺少接收时刻");
            }
            auto end=line.find(',',field+1);
            if (end==std::string::npos) throw std::runtime_error("缺少发生时刻");
            if (std::stod(line.substr(field+1,end-field-1))<=at) std::cout << line << '\n';
        }
    } catch(const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
