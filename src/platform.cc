#include "platform.hh"
#include <filesystem>
#include <system_error>
#include <stdexcept>
#include <string>
#include <cstdlib>

namespace fs = std::filesystem;

// return os as str
// win,mac,linux,bsd
// exit if not supported os
static std::string getOS()
{
	#ifdef defined(_WIN32)
		return "win";
	#elif defined(__APPLE__) && defined(__MACH__)
		return "mac";
	#elif defined(__linux__)
		return "linux";
	#elif defined(__FreeBSD__)
		return "bsd";
	#else
		std::cerr << "Unsupported OS :(\n";
		std::exit(1);
}


// get config dir
fs::path confDir() 
{
	fs::path cDir;
	#ifdef _WIN32 // windows
		const char* base = std::getenv("APPDATA");
		if (!base) throw std::runtime_error("Couldn't get APPDATA :(");
		cDir = fs::path(base)/"snatched";

	#elif defined(__APPLE__) && defined(__MACH__) // mac
		const char* home = std::getenv("HOME");
		if (!home) throw std::runtime_error("Couldn't get HOME :(");
		cDir = fs::path(home)/"Library"/"Application Support"/"snatched";

	#elif defined (__linux__) || defined(__FreeBSD__) // linux + bsd
		const char* base = std::getenv("XDG_CONFIG_HOME");
		if (base && *base) cDir = fs::path(base)/"snatched";
		else
		{
			const char* home = std::getenv("HOME");
			if (!home) throw std::runtime_error("Couldn't get HOME :(");
			cDir = fs::path(home)/".config"/"snatched";
		}

	#else
		throw std::runtime_error("Unknown OS");
	#endif

	// create config dir if not exists
	std::error_code e;
	fs::create_directories(cDir,e);
	if (e) throw fs::filesystem_error("Couldn't create config dir",cDir,e);

	return cDir;
}