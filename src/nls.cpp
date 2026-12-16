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
#include <vector>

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

	nothrow_stl::vector<nothrow_stl::vector<posix::dir_member_type>> dir_blocks;
	if (paths.is_empty())
	{
		if (not paths.emplace_back("."))
		{
			posix::log_error_line("nls: std::vector went broken");
			return 1;
		}
	}

	for (const auto& dir_path : paths)
	{
		nothrow_stl::vector<posix::dir_member_type> dir_members;
		if (not posix::get_dir_list(dir_members, dir_path))
			return 1;
		for (auto& member : dir_members)
		{
			if (not posix::get_path_category(
					member.category,
					dir_path,
					member.name) or
				not posix::get_path_executable_status(
					member.is_executable,
					dir_path,
					member.name)
				)
				return 1;
		}
		if (not dir_blocks.push_back(std::move(dir_members)))
		{
			posix::log_error_line("nls: std::vector went broken");
			return 1;
		}
	}

	std::size_t index = 0;
	for (const auto& block : dir_blocks)
	{
		if (dir_blocks.get_size() > 1)
			std::printf("%s:\n", paths[index].data());

		for( const auto& member : block)
			member.print_self();

		if (dir_blocks.get_size() > 1 and index != dir_blocks.get_size() - 1)
			std::puts("");

		++index;
	}
}
