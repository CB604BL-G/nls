cmake_minimum_required(VERSION 3.20)

project(
	NLS
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

add_executable(
	nls
	"src/nls.cpp"
	"src/posix/get_dir_list.cpp"
	"src/posix/get_path_category.cpp"
	"src/posix/get_path_executable_status.cpp"
	"src/posix/log_error_line.cpp"

	# Directory Entries
	"src/directory_entry/basic_metadata_types/regular_file.cpp"
	"src/directory_entry/basic_metadata_types/directory.cpp"
	"src/directory_entry/basic_metadata_types/symbolic_link.cpp"
	"src/directory_entry/basic_metadata_types/block_special_file.cpp"
	"src/directory_entry/basic_metadata_types/character_special_file.cpp"
	"src/directory_entry/basic_metadata_types/named_pipe.cpp"
	"src/directory_entry/basic_metadata_types/socket.cpp"
)

target_include_directories(
	nls PRIVATE
	"src"
)
