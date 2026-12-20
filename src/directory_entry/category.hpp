#pragma once

#include <string_view>
namespace directory_entry
{
	enum class category
	{
		regular_file,
		directory,
		symbolic_link,
		block_special_file,
		character_special_file,
		named_pipe,
		socket
	};

	[[nodiscard]]
	bool get_category(
		category& result,
		std::string_view directory_path,
		std::string_view entry_name
	) noexcept;
}
