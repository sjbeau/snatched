#include "snatch.hh"
#include <vector>
#include <stdexcept>
#include <string>
#include <variant>
#include <iostream>

#include <filesystem>
namespace fs = std::filesystem;

#include "platform.hh"
#include "waste.hh"
#include "actions.hh"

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
	fs::path dest, // crap files dest
	const std::vector<fs::path>& roots, // start search dir
	bool strict,
	bool log,
	bool go
)
{
	// TODO handle bin for windows
	dest = (dest == "/bin") ? getBin() : dest;  // replace dest w bin path if /bin

	// loop thru roots clearing files
	for (fs::path root : roots)
	{
		if (!fs::exists(root)) throw std::runtime_error("root not found " + root.string());

		std::vector<std::vector<std::variant<int,std::string,fs::path>>> dirContents = getDirInfo(root, true);
		for (std::vector entry : dirContents) // temp to go thru each outputting finding
		{
			std::cout <<  std::get<int>(entry[0])
						<< " | "
						<< std::get<std::string>(entry[1])
						<< " at "
						<< std::get<fs::path>(entry[2])
						<< '\n';
		}
	}
	return true;
}