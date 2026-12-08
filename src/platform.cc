#include "platform.hh"
#include <string>

// return platform name
static std::string getP()
{
	// find platform and return name
	// names: win mac linux bsd other
	#if defined(_WIN32)
		return "win"
	#elif defined(__APPLE__) && defined(__MACH__)
		return "mac"
	#elif defined(__linux__)
		return "linux"
	#elif defined(__FreeBSD__)
		return "bsd"
	#else
		return "other"
	#endif
	
}