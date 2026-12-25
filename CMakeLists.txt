cmake_minimum_required(VERSION 3.20)

project(
	NLS
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

add_executable(
	nls
	"src/nls.cpp"
	"src/posix/log_error_line.cpp"

	"src/global_configs.cpp"
	"src/printer_type.cpp"

	"src/directory/metadata_type.cpp"
	"src/directory_entry/common_metadata_type.cpp"
	"src/directory_entry/metadata_type.cpp"
	"src/directory_entry/category.cpp"

	# Directory Entries
	"src/directory_entry/basic_metadata_types/regular_file.cpp"
	"src/directory_entry/basic_metadata_types/directory.cpp"
	"src/directory_entry/basic_metadata_types/symbolic_link.cpp"
	"src/directory_entry/basic_metadata_types/block_special_file.cpp"
	"src/directory_entry/basic_metadata_types/character_special_file.cpp"
	"src/directory_entry/basic_metadata_types/named_pipe.cpp"
	"src/directory_entry/basic_metadata_types/socket.cpp"
)

target_precompile_headers(
	nls PRIVATE
	<vector>
	<string>
	<memory>
	<algorithm>
	<ranges>
	<concepts>
	<iterator>
	<type_traits>
	<utility>
	<functional>
)

target_include_directories(
	nls PRIVATE
	"src"
)

include(GNUInstallDirs)

install(
	TARGETS nls
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
