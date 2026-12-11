// eval given file for important or waste

#pragma once
#include <filesystem>

namespace fs = std::filesystem;

bool eval(fs::path& f);