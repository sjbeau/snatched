#include "snatch.hh"
#include <filesystem>
#include <vector>
namespace fs = std::filesystem;

int doSnatch(
	const fs::path& dest, // crap files dest
	const std::vector<fs::path>& root, // start search dir
	bool strict,
	bool log,
	bool go
)
{
	return 0;
}