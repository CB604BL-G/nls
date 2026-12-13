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

	std::vector<std::string_view> paths;
	for (const auto& arg : arg_span)
	{
		if (arg[0] != '-' or
			(arg[0] == '-' and strlen(arg) == 1))
		{
			paths.emplace_back(arg);
		}
		if (not strcmp(arg, "--help"))
		{
			puts("我也不知道");
			return 0;
		}
	}

	std::vector<std::vector<posix::dir_member_type>> dir_blocks;
	if (paths.empty())
		paths.emplace_back(".");

	for (const auto& dir_path : paths)
	{
		std::vector<posix::dir_member_type> dir_members;
		if (not posix::get_dir_list(dir_members, dir_path))
			return 1;
		dir_blocks.push_back(std::move(dir_members));
	}

	std::size_t index = 0;
	for (const auto& block : dir_blocks)
	{
		if (dir_blocks.size() > 1)
			std::printf("%s:\n", paths[index].data());

		for( const auto& member : block)
			std::puts(member.name.data());

		if (dir_blocks.size() > 1 and index != dir_blocks.size() - 1)
			std::puts("");

		++index;
	}
}
