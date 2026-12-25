#include "directory_entry/basic_metadata_types.hpp"
#include "nerd_icon/item_type.hpp"
#include <string_view>
#include <utility>

std::string_view
directory_entry::basic_metadata_types::directory::
get_style() const noexcept
{
	return "0;1;34";
}

const nerd_icon::item_type&
directory_entry::basic_metadata_types::directory::
get_icon() const noexcept
{
	return nerd_icon::directory_default;
}

bool
directory_entry::basic_metadata_types::directory::
get_metadata(common_metadata_type&& common) noexcept
{
	common_metadata = std::move(common);
	return true;
}

void
directory_entry::basic_metadata_types::directory::
print_unique_metadata() const noexcept {}
