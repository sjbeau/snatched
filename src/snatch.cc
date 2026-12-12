#include "snatch.hh"
#include <filesystem>
namespace fs = std::filesystem;

int doSnatch(
	const fs::path& dest, // crap files dest
	const fs::path& root, // start search dir
	bool strict,
	bool log,
	bool go
)
{
	return 0;
}