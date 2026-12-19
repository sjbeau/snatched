#pragma once
#include <filesystem>
#include <system_error>

namespace fs = std::filesystem;

bool rmF(const fs::path& f, std::error_code& e);
bool rmDir(const fs::path& d, std::error_code& e);
bool mvFD(const fs::path& ifd, const fs::path& ofd, std::error_code& e);

bool eval(const fs::path& root, const fs::path& dest);