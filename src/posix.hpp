#pragma once

#include <string>
#include <string_view>
#include <vector>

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
		std::vector<dir_member_type>& save_to,
		std::string_view path) noexcept;
}
