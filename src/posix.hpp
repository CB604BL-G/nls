#pragma once

#include "nothrow_stl/vector.hpp"
#include <cstdio>
#include <string>
#include <string_view>
#include <unistd.h>

namespace posix
{
	enum class path_category
	{
		regular,
		directory,
		symlink,
		dangling_symlink,
		socket
	};
	
	struct dir_fd
	{
		int value;
		explicit dir_fd(std::string_view dir_path) noexcept:
			value(open(dir_path.data(), O_RDONLY | O_DIRECTORY | O_CLOEXEC))
		{}

		operator bool() noexcept { return value >= 0; }

		~dir_fd() noexcept { close(value); }
	};

	struct dir_member_type
	{
		std::string name;
		bool should_be_hidden;
		path_category category;
		bool is_executable;

		const char* get_style() const noexcept
		{
			switch (category)
			{
			case posix::path_category::regular:
				return is_executable ? "\033[0;32;1m" : "";
			case posix::path_category::directory:
				return "\033[0;34;1m";
			case posix::path_category::symlink:
				return "\033[0;3;4;36;1m";
			case posix::path_category::dangling_symlink:
				return "\033[0;3;4;31;1m";
			case posix::path_category::socket:
				return "\033[0;35;1m";
			}
		}

		void print_self() const noexcept
		{
			std::printf(
				"%s%.*s\033[0m\n",
				get_style(),
				static_cast<int>(name.length()),
				name.data());
		}
	};
	
	void log_error_line(std::string_view msg) noexcept;
	
	bool get_dir_list(
		nothrow_stl::vector<dir_member_type>& save_to,
		std::string_view path) noexcept;

	bool get_path_category(
		path_category& category_result,
		std::string_view dir_path,
		std::string_view member_name) noexcept;

	bool get_path_executable_status(
		bool& is_executable,
		std::string_view dir_path,
		std::string_view member_name) noexcept;
}
