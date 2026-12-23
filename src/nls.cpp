#include "directory/metadata_type.hpp"
#include "nothrow_stl/vector.hpp"
#include "posix.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <span>
#include <string_view>
#include <unistd.h>
#include <utility>

auto main(int argc, char** args) -> int
{
	std::span<char*> arg_span{args + 1, args + argc};

	nothrow_stl::vector<std::string_view> paths;
	for (const auto& arg : arg_span)
	{
		if (arg[0] != '-' or
			(arg[0] == '-' and strlen(arg) == 1))
		{
			if (not paths.emplace_back(arg))
			{
				posix::log_error_line("nls: std::vector went broken");
				return 1;
			}
		}
		if (not strcmp(arg, "--help"))
		{
			std::puts("Usage:");
			std::puts("nls [dir]...");
			return 0;
		}
	}

	if (paths.is_empty())
	{
		if (not paths.emplace_back("."))
		{
			posix::log_error_line("nls: std::vector went broken");
			return -1;
		}
	}

	nothrow_stl::vector<directory::metadata_type> dirs;
	for (const auto& path : paths)
	{
		directory::metadata_type dir;
		if (not dir.get_metadata(path))
			return -1;

		if (not dirs.push_back(std::move(dir)))
		{
			posix::log_error_line("nls: std::vector went broken");
			return -1;
		}
	}

	std::size_t index = 0;
	for (const auto& dir : dirs)
	{
		dir.print_self(
			dirs.get_size() > 1,
			index == dirs.get_size() - 1);
		++index;
	}
}
