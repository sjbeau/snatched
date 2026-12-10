#include "platform.hh"
#include <iostream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <system_error>

namespace fs = std::filesystem;

// return platform name
static std::string getP()
{
	// find platform and return name
	// names: win mac linux bsd other
	#if defined(_WIN32)
		return "win";
	#elif defined(__APPLE__) && defined(__MACH__)
		return "mac";
	#elif defined(__linux__)
		return "linux";
	#elif defined(__FreeBSD__)
		return "bsd";
	#else
		std::cerr << "OS not recognised.\n";
		std::exit(1);
	#endif
}