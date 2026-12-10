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

// sys actions
// include err codes

// remove file
bool rmF(const fs::path& f, std::error_code& e)
{
	e.clear();
	return fs::remove(f,e);
}

// remove dir
bool rmDir(const fs::path& d, std::error_code& e)
{
	e.clear();
	return fs::remove_all(d,e) >0;
}

// move file/dir
bool mvFD(const fs::path& ifd, const fs::path& ofd, std::error_code& e)
{
	e.clear();
	fs::rename(ifd,ofd,e);
	return !ec;
}