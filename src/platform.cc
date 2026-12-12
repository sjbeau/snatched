#include "platform.hh"
#include <filesystem>
#include <system_error>
#include <stdexcept>
#include <string>
#include <cstdlib>
#include <vector>
#include <optional>

namespace fs = std::filesystem;

// return os as str
// win,mac,linux,bsd
// exit if not supported os
static std::string getOS()
{
	#if defined(_WIN32)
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

const std::string os = getOS();

// get config dir
// TODO: rename vars like `base` better
fs::path confDir() 
{
	fs::path cDir;
	if (os == "win")
	{
		const char* base = std::getenv("APPDATA");
		if (!base) throw std::runtime_error("Couldn't get APPDATA :(");
		cDir = fs::path(base)/"snatched";
	}
	else if (os == "mac")
	{
		const char* home = std::getenv("HOME");
		if (!home) throw std::runtime_error("Couldn't get HOME :(");
		cDir = fs::path(home)/"Library"/"Application Support"/"snatched";
	}
	else // linux + bsd
	{
		const char* base = std::getenv("XDG_CONFIG_HOME");
		if (base && *base) cDir = fs::path(base)/"snatched";
		else
		{
			const char* home = std::getenv("HOME");
			if (!home) throw std::runtime_error("Couldn't get HOME :(");
			cDir = fs::path(home)/".config"/"snatched";
		}
	}

	// create config dir if not exists
	std::error_code e;
	fs::create_directories(cDir,e);
	if (e) throw fs::filesystem_error("Couldn't create config dir",cDir,e);

	return cDir;
}


// convert env to path
static std::optional<fs::path> envPath(const char*nm)
{
	;;
}

// returns vector of dirs to search
// only one root now, but can expand later
std::vector<fs::path> getRoots()
{
	std::vector<fs::path> roots;
	const char*cache;
	if (os == "win")
	{
		cache = envPath("LOCALAPPDATA");
		if (!cache) throw std::runtime_error("Couldn't get APPDATA :(");
		roots = { cache };
	}
	else if (os == "mac")
	{
		cache = std::envPath("XDG_CACHE_HOME");
		if (!cache)
		{
			if (const char*home = envPath("HOME"))
			{
				cache = *home/"Library"/"Caches";
			}
		}
		roots = { cache };
	}
	else // linux,bsd
	{
		cache = envPath("XDG_CACHE_HOME");
		if (const char*home = envPath("HOME"))
		{
			cache = *home/".cache";
		}
		roots = { cache };
	}
	if (roots) return roots;
	else throw std::runtime_error("No roots found");
}