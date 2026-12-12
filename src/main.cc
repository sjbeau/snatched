#include <iostream>
#include <string>
#include <vector>

#include <filesystem>
namespace fs = std::filesystem;

#include "snatch.hh"
#include "platform.hh"

#include <CLI/CLI.hpp> // licenses/CLI11


int main(int argc, char** argv)
{
	CLI::App cli{"Wipe your useless files"};
	cli.require_subcommand(1);

	// recv given flags
	// bool flag = false;
	bool go = false; // dont ask just go

	// def flags
	// cli.add_flag("-f,--flag", flag, "description");
	cli.add_flag("-g,--go", go, "Don't confirm anything, just go");
	// TODO flag to perm rm waste instead of going to bin | -p?


	// SNATCH
	// snatch cmd setup
	CLI::App* snatch = cli.add_subcommand("snatch", "Start wiping waste files");
	bool snatch_strict = false; // get user perm before change /dir
	bool snatch_log = false;	// make log file in pwd w file diff
	fs::path snatch_dest = "/bin"; // `/bin` or path	/bin mocks path - not real path
	std::vector<fs::path> snatch_roots = getRoots();   // start search dirs

	// ask perm b4 change
	snatch->add_flag(
		"-s,--strict",
		snatch_strict,
		"Ask permission before changing any directory"
	);
	// mk log w diff
	snatch->add_flag(
		"-l,--log",
		snatch_log,
		"Create log file in PWD showing changes"
	);
	// start search dir
	snatch->add_option(
		"-r,--root",
		snatch_roots,
		"Root search directory"
	);
	snatch->add_option(
		"-d,--dest",
		snatch_dest,
		"Set waste file removal destination"
	);



	CLI11_PARSE(cli, argc, argv);



	// run commands
	if (*snatch)
	{
		try
		{
			int r_snatch = doSnatch(
				// dest
				// root
				// strict
				// log
				// go
				snatch_dest,
				snatch_roots,
				snatch_strict,
				snatch_log,
				go
			);
			return r_snatch;
		}
		catch (const std::exception& e)
		{
			std::cerr << "Err: " << e.what() << '\n';
			return 1;
		}
	}


	if (go) std::cout << "go\n";

	return 0;
}