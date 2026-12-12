#include "snatch.hh"
#include <filesystem>
#include <vector>
namespace fs = std::filesystem;

bool doSnatch(
	const fs::path& dest, // crap files dest
	const std::vector<fs::path>& roots, // start search dir
	bool strict,
	bool log,
	bool go
)
{
	return true;
}