#include "waste.hh"
#include <vector>
#include <variant>
#include <string>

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
		else if (entry.is_regular_file()) fOrd = "file";
		else continue;

		// entry data to append
		std::vector<std::variant<fs::path,std::string> eData;
		eData.push_back(entry.path());
		eData.push_back(fOrD);

		entries.push_back(eData);
	}
	return entries;
}

std::vector<std::vector<std::variant<int, std::string, fs::path>>> eval(const fs::path& dir)
{
	const auto content = dirContent(dir);
	
}