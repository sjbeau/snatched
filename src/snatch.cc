#include "snatch.hh"
#include <vector>
#include <stdexcept>
#include <string>
#include <iostream>
#include <variant>

#include <filesystem>
namespace fs = std::filesystem;

#include "platform.hh"
#include "waste.hh"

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

		std::cout << "Waste files for root " << root << ":\n\n";
		// omds
		// vector of waste files as vector with id num, and location
		std::vector<std::vector<std::variant<int, std::string, fs::path>>> waste = eval(root);
		
		// each waste item
		for (auto& wi : waste)
		{
			std::cout << std::get<int>(wi[0])
						<< " | is "
						<< std::get<std::string>(wi[1])
						<< " at "
						<< std::get<fs::path>(wi[2]).string()
						<< '\n';
		}
	}

	return true;
}