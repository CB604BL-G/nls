#pragma once

#include "directory_entry/common_metadata_type.hpp"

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
		const status_type& status
	) noexcept;
}
