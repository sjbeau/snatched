#pragma once
#include <filesystem>
#include <system_error>
#include <vector>
#include <variant>
#include <string>

namespace fs = std::filesystem;

bool rmF(const fs::path& f, std::error_code& e);
bool rmDir(const fs::path& d, std::error_code& e);
bool mvFD(const fs::path& ifd, const fs::path& ofd, std::error_code& e);

std::vector<std::vector<std::variant<int,std::string,fs::path>>> eval(const fs::path& root, const fs::path& dest);