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
)

target_include_directories(
	nls PRIVATE
	"src"
)
