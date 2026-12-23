#pragma once

#include "directory_entry/basic_metadata_types.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include <optional>
#include <string_view>
#include <type_traits>

namespace directory_entry
{
	struct metadata_type
	{
		metadata_storage_type storage = std::nullopt;

		bool has_metadata() const noexcept;

		[[nodiscard]]
		bool get_metadata(
			int directory_fd,
			std::string_view entry_name
		) noexcept;

		const common_metadata_type& get_common_metadata() const noexcept;

		void print_self() const noexcept;
	};

	static_assert(
		std::is_nothrow_move_constructible_v<metadata_type>);
}
