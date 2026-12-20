#pragma once

#include "directory_entry/metadata_type.hpp"
#include "nothrow_stl/vector.hpp"
#include <string_view>

namespace directory
{
	struct metadata_type
	{
		nothrow_stl::vector<directory_entry::metadata_type> entries;
		std::string_view self_path;
	};
}
