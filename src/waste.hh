// eval given file for important or waste

#pragma once
#include <vector>
#include <variant>
#include <string>

#include <filesystem>
namespace fs = std::filesystem;

std::vector<std::vector<std::variant<int, std::string, fs::path>>> eval(const fs::path& dir);