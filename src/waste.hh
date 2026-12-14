// eval given file for important or waste

#pragma once
#include <vector>
#include <variant>
#include <string>

#include <filesystem>
namespace fs = std::filesystem;

bool eval(const fs::path& dir, const fs::path& dest);