#pragma once
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

fs::path confDir();

std::vector<fs::path> getRoots();
fs::path getBin();