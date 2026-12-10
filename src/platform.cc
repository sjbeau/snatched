#include "platform.hh"
#include <cstdlib>
#include <filesystem>
#include <system_error>
#include <stdexcept>

namespace fs = std::filesystem;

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


// all config stuff

// get config dir
static fs::path confDir() 
{
	#ifdef _WIN32
		const char* base = std::getenv("APPDATA");
		if (!base) throw std::runtime_error("Couldn't get APPDATA :(");
		return fs::path(base)/"snatched";

	#elif defined(__APPLE__) && defined(__MACH__)
		const char* home = std::getenv("HOME");
		if (!home) throw std::runtime_error("Couldn't get HOME :(");
		return fs::path(home)/"Library"/"Application Support"/"snatched";

	#elif defined (__linux__) || defined(__FreeBSD__)
		const char* base = std::getenv("XDG_CONFIG_HOME");
		if (base && *base) return fs::path(base)/"snatched";

		const char* home = std::getenv("HOME");
		if (!home) throw std::runtime_error("Couldn't get HOME :(");
		return fs::path(home)/".config"/"snatched";

	#else
		throw std::runtime_error("Unknown OS");
	#endif
}