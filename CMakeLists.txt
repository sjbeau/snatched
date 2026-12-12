cmake_minimum_required(VERSION 3.14)
project(snatched LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
	CLI11
	GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
	GIT_TAG v2.7.2
)
FetchContent_MakeAvailable(CLI11)

add_executable(snatched
	src/main.cc
	src/snatch.cc
	src/waste.cc
	src/platform.cc
	src/actions.cc
)
target_compile_features(snatched PRIVATE cxx_std_17)
target_link_libraries(snatched PRIVATE CLI11::CLI11)