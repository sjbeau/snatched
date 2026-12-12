#include "snatch.hh"
#include <vector>
#include <stdexcept>
#include <string>

#include <filesystem>
namespace fs = std::filesystem;

/*
TODO
	loop thru each root
	check for dest other than /bin
	replace /bin placeholder w bin dir for os
	loop thru files in dir
	eval file
	clear/skip file
*/

bool doSnatch(
	const fs::path& dest, // crap files dest
	const std::vector<fs::path>& roots, // start search dir
	bool strict,
	bool log,
	bool go
)
{
	// loop thru roots clearing files
	for (fs::path root : roots)
	{
		if (!fs::exists(root)) throw std::runtime_error("root not found " + root.string());
	}

	return true;
}