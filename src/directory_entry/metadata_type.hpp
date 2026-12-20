#pragma once

#include "directory_entry/basic_metadata_types.hpp"
#include <string>

namespace directory_entry
{
	struct metadata_type
	{
		metadata_storage_type storage;
		std::string name;

		bool has_metadata() const noexcept;

		void print_self() const noexcept;
	};
}
