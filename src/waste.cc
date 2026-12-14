#include "waste.hh"
#include <vector>
#include <variant>
#include <string>
#include <iostream>

#include <filesystem>
namespace fs = std::filesystem;

// returns paths and types to all dir entries
static std::vector<std::vector<std::variant<fs::path,std::string>>> dirContent(const fs::path& dir)
{
	std::vector<std::vector<std::variant<fs::path,std::string>>> entries;
	for (const fs::directory_entry& entry : fs::directory_iterator(dir))
	{
		std::string fOrD;

		// get entry type
		if (entry.is_directory()) fOrD = "dir";
		else if (entry.is_regular_file()) fOrD = "file";
		else continue;

		// entry data to append
		std::vector<std::variant<fs::path,std::string>> eData;
		eData.push_back(fOrD);
		eData.push_back(entry.path());

		entries.push_back(eData);
	}
	return entries;
}

bool eval(const fs::path& root, const fs::path& dest)
{
	const auto content = dirContent(root);
	std::vector<std::vector<std::variant<int,std::string,fs::path>>> dir;

	// apply id num to
	int id = 1;
	// separate loops 1 for dirs 1 for files
	//		so when outputting: shows dirs first then files
	for (auto& e : content)
	{
		if (std::get<std::string>(e[0]) != "dir") continue; // check for dir
		std::vector<std::variant<int,std::string,fs::path>> dirInfo;
		dirInfo.push_back(id);
		dirInfo.emplace_back(std::get<std::string>(e[0]));
		dirInfo.emplace_back(std::get<fs::path>(e[1]));

		dir.push_back(dirInfo);
		++id;
	}
	for (auto& e : content)
	{
		if (std::get<std::string>(e[0]) != "file") continue; // check for file
		std::vector<std::variant<int,std::string,fs::path>> dirInfo;
		dirInfo.push_back(id);
		dirInfo.emplace_back(std::get<std::string>(e[0]));
		dirInfo.emplace_back(std::get<fs::path>(e[1]));

		dir.push_back(dirInfo);
		++id;
	}

	return true;
}