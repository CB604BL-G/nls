#pragma once

#include "nothrow_stl/vector.hpp"
#include <string>
#include <string_view>

namespace posix
{
	enum class path_category
	{
		file,
		dir,
		link
	};
	
	struct dir_member_type
	{
		std::string name;
		bool should_be_hidden;
	};
	
	void log_error_line(std::string_view msg) noexcept;
	
	bool get_dir_list(
		nothrow_stl::vector<dir_member_type>& save_to,
		std::string_view path) noexcept;
}
