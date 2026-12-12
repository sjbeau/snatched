#pragma once
#include <filesystem>
namespace fs = std::filesystem;

int doSnatch(
	const std::string& dest, // crap files dest
	const std::string& root, // start search dir
	bool strict,
	bool log,
	bool go
);