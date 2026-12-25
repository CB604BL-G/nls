#include "directory_entry/basic_metadata_types.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include "nerd_icon/item_type.hpp"
#include <fcntl.h>
#include <string_view>
#include <sys/stat.h>
#include <utility>

std::string_view
directory_entry::basic_metadata_types::regular_file::
get_style() const noexcept
{
	return is_executable
		? "0;32;1"
		: "0";
}

const nerd_icon::item_type&
directory_entry::basic_metadata_types::regular_file::
get_icon() const noexcept
{
	return is_executable
		? nerd_icon::regular_file_executable_default
		: nerd_icon::regular_file_default;
}

bool
directory_entry::basic_metadata_types::regular_file::
get_metadata(common_metadata_type&& common) noexcept
{
	common_metadata = std::move(common);
	is_executable =
		(S_ISREG(common_metadata.status.st_mode) and
		(common_metadata.status.st_mode & (S_IXUSR|S_IXGRP|S_IXOTH)));

	return true;
}

void
directory_entry::basic_metadata_types::regular_file::
print_unique_metadata() const noexcept {}
