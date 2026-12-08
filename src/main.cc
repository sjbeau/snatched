#include <iostream>
// #include <filesystem>
#include <string>
#include "snatch/snatch.hh"

#include <CLI/CLI.hpp>

// namespace fs = std::filesystem;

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


	// SNATCH
	// snatch cmd setup
	CLI::App* snatch = cli.add_subcommand("snatch", "Start wiping waste files");
	bool snatch_strict = false; // get user perm before change /dir
	bool snatch_log = false;	// make log file in pwd w file diff
	std::string snatch_dest = "bin"; // bin or path	fs::path?
	std::string snatch_root = "??????";   // start search dir	fs::path? 						!!!!! FILL IN !!!!!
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
	snatch->add_flag(
		"-r,--root",
		snatch_root,
		"Root search directory"
	)
	snatch->add_option(
		"-d,--dest",
		snatch_dest,
		"Set waste file removal destination"
	);



	CLI11_PARSE(cli, argc, argv);



	// run commands
	if (*snatch) {
		int r_snatch = snatch(
			// dest
			// root
			// strict
			// log
			// go
			snatch_dest,
			snatch_root,
			snatch_strict,
			snatch_log,
			go
		);
		return r_snatch;
	}


	if (go) std::cout << "go\n";

	return 0;
}