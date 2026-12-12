#include "platform.hh"
#include <filesystem>
#include <system_error>
#include <stdexcept>
#include <string>
#include <cstdlib>
#include <vector>
#include <optional>

namespace fs = std::filesystem;
namespace opt = std::optional;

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
	#endif
}

const std::string os = getOS();

// get config dir
fs::path confDir() 
{
	fs::path cDir;
	if (os == "win")
	{
		const char* appdat = std::getenv("APPDATA");
		if (!appdat) throw std::runtime_error("Couldn't get APPDATA :(");
		cDir = fs::path(appdat)/"snatched";
	}
	else if (os == "mac")
	{
		const char* home = std::getenv("HOME");
		if (!home) throw std::runtime_error("Couldn't get HOME :(");
		cDir = fs::path(home)/"Library"/"Application Support"/"snatched";
	}
	else // linux + bsd
	{
		const char* cfg = std::getenv("XDG_CONFIG_HOME");
		if (cfg && *cfg) cDir = fs::path(cfg)/"snatched";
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
static std::opt<fs::path> envPath(const char*nm)
{
	if (const char*env = std::getenv(nm); env && *env) return fs::path(env);
	return std::nullopt;
}

// returns vector of dirs to search
// only one root now, but can expand later
std::vector<fs::path> getRoots()
{
	std::opt<fs::path> cache;
	if (os == "win") cache = envPath("LOCALAPPDATA");
	else if (os == "mac")
	{
		cache = envPath("XDG_CACHE_HOME");
		if (auto home = envPath("HOME"); !cache && home)
		{
			cache = *home/"Library"/"Caches";
		}
	}
	else // linux,bsd
	{
		cache = envPath("XDG_CACHE_HOME");
		if (auto home = envPath("HOME"); !cache && home)
		{
			cache = *home/".cache";
		}
	}
	if (cache) return { *cache };
	throw std::runtime_error("No roots found");
}

// get bin directory for os
fs::path getBin()
{
	if (os == "win")
	{
		binDir = "windows"; // placeholder, replaced by doSnatch
	}
	else if (os == "mac")
	{
		std::opt<fs::path> home = envPath("HOME");
		if (!home || home->empty()) throw std::runtime_error("Couldn't get HOME :(");

		return *home/".Trash";
	}
	else // linux,bsd
	{
		std::opt<fs::path> dataHome = envPath("XDG_DATA_HOME"); // ~/.local/share
		if (dataHome && !dataHome->empty() && dataHome->is_absolute()) return *dataHome/"Trash"; // check datahome exists properly + return

		std::opt<fs::path> home = envPath("HOME"); // backup go home
		if (!home || home->empty()) throw std::runtime_error("Couldn't get HOME :(");
		return *home/".local"/"share"/"Trash";
	}
}