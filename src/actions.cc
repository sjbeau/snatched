#include "actions.hh"
#include <filesystem>
#include <system_error>

#include <vector>
#include <variant>
#include <string>

#include <iostream> // temp

namespace fs = std::filesystem;

// include err codes
// in file e.message for err msg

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
	return !e;
}



// returns paths and types to all dir entries
static std::vector<std::vector<std::variant<fs::path,std::string>>> dirContent(const fs::path& dir, bool recursive)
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

		// if recursive, call self for all directories
		// lets itself look down all branches of a dir
		if (fOrD == "dir" && recursive)
		{
			// call self + append to back
			auto recursiveC = dirContent(entry.path(), true);
			for (auto recursiveE : recursiveC) entries.push_back(recursiveE);
		}
	}
	return entries;
}

// return file content
// dir first
// file second
// other types ignored
std::vector<std::vector<std::variant<int,std::string,fs::path>>> getDirInfo(const fs::path& root, bool recursive)
{
	const auto content = dirContent(root, recursive);
	std::vector<std::vector<std::variant<int,std::string,fs::path>>> dir;

	// apply id num to
	int id = 1;
	// separate loops 1 for dirs 1 for files
	//		so when outputting: shows dirs first then files
	// dirs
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
	// files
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

	return dir; // vector of all dir content
}