#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include "setting.hpp"

namespace fs = std::filesystem;

//以下はiniファイル読み取り操作に関連する操作
namespace{
    std::string trim(std::string_view sv){
        while(!sv.empty() && std::isspace(static_cast<unsigned char>(sv.front()))){
            sv.remove_prefix(1);
        }
        while(!sv.empty() && std::isspace(static_cast<unsigned char>(sv.back()))){
            sv.remove_prefix(1);
        }
        return std::string(sv);
    }
    void strip_comment(std::string& line){
        const std::size_t pos = line.find_first_not_of(";#");
        if(pos != std::string::npos){
            line.erase(pos);
        }
    }
}

bool load_ini(const fs::path& path, IniData& out){
    std::ifstream ifs(path);
    if(!ifs.is_open()){
        return false;
    }

    out.clear();
    std::string current_section;
    std::string line;

    while(std::getline(ifs, line)){
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }

        strip_comment(line);
        const std::string trimmed = trim(line);
        if(trimmed.empty()){
            continue;
        }
    }
    return true;
}

bool save_ini(
    const std::filesystem::path& path,
    const IniData& data,
    const std::string& header_comment
) {
    fs::path tmp_path = path;
    tmp_path += ".tmp";

    {
        //|で区切ることによって、複数のstd::iosから始まるオープンモードフラグを渡している。
        std::ofstream ofs(tmp_path, std::ios::binary | std::ios::trunc);
        if(!ofs.is_open()){return false;}
        //ヘッダーコメント(例: ;Game Settings)などを先頭に付ける。その後2行改行する。
        if(!header_comment.empty()){
            ofs << "; " << header_comment << "\n\n";
        }

        std::vector<std::string> sections;
        sections.reserve(data.size());
        for(const auto& [sec_name, _] : data){
            sections.push_back(sec_name);
        }
        //以下のsortにおいては、ラムダ関数([キャプチャ](引数){関数本体}を用いて、グローバルセクションを考慮する。)
        //どちらの要素も非空である場合、a<bがtrueならそのままである、という式で評価する。大文字小文字の混在に注意。
        std::sort(
        sections.begin(),
        sections.end(),
        [](const std::string& a, const std::string& b){
            if(a.empty() != b.empty()) return a.empty();
            return a < b;
        });

        bool first_section = true;
        for(const auto& sec_name : sections){
            const auto& kv_map = data.at(sec_name);

            if(!first_section){
                ofs << "\n";
            }
            if(!sec_name.empty()){
                ofs << "[" << sec_name << "]\n";
            }
            std::vector<std::string> keys;
            keys.reserve(kv_map.size());
            for(const auto& [k, _] : kv_map){
                keys.push_back(k);
            }
            std::sort(keys.begin(), keys.end());

            for(const auto& k : keys) {
                std::string val = kv_map.at(k);
                std::replace(val.begin(), val.end(), '\r', ' ');
                std::replace(val.begin(), val.end(), '\n', ' ');
                ofs << k << " = " << val << "\n";
            }
            first_section = false;
        }

        ofs.flush();
        if(!ofs.good()){
            return false;
        }
    }

    std::error_code ec;
    //ここでは、rename関数を用いて新しいファイルを置き換えている。
    //一時的にテンプレートで保存しておき、問題なく出力を完了した時に置き換える仕組みになっている。
    fs::rename(tmp_path, path, ec);
    if(ec){
        fs::remove(path, ec);
        ec.clear();
        fs::rename(tmp_path, path, ec);
    }

    return !ec;
}

// void make_default_file(){
//     fs::path filePath = "settings.txt";
//     if(!fs::exists(filePath)){
//         Settings settings{
//         640,
//         360
//     };
//     //書き込む操作
//     }
// }