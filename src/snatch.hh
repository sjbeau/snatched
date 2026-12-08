#pragma once
#include <string>

int snatch(
	std::string dest, // crap files dest
	std::string root, // start search dir
	bool strict,
	bool log,
	bool go
);