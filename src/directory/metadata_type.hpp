#pragma once

#include "directory_entry/metadata_type.hpp"
#include "nothrow_stl/vector.hpp"
#include <string_view>
#include <type_traits>

namespace directory
{
	struct metadata_type
	{
		nothrow_stl::vector<directory_entry::metadata_type> entries;
		std::string_view self_path = "";
		
		[[nodiscard]]
		bool get_metadata(std::string_view directory_path) noexcept;

		void print_self(bool print_header, bool is_last) const noexcept;
	};

	static_assert(
		std::is_nothrow_move_constructible_v<metadata_type>);
}
