// setting.hpp
#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>

using IniSection = std::unordered_map<std::string, std::string>;
using IniData = std::unordered_map<std::string, IniSection>;

bool save_ini(
    const std::filesystem::path& path,
    const IniData& data,
    const std::string& header_comment = "");