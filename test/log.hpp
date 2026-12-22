#pragma once
#include <filesystem>
#include <string>
#include <vector>

using LogData = std::string;

bool save_log(
    const std::filesystem::path& path,
    const LogData& log
);