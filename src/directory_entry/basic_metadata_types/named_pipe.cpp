#include "directory_entry/basic_metadata_types.hpp"
#include <string_view>
#include <utility>

std::string_view
directory_entry::basic_metadata_types::named_pipe::
get_style() const noexcept
{
	return "0;33";
}

bool
directory_entry::basic_metadata_types::named_pipe::
get_metadata(common_metadata_type&& common) noexcept
{
	common_metadata = std::move(common);
	return true;
}

void
directory_entry::basic_metadata_types::named_pipe::
print_unique_metadata() const noexcept {}
