#include "directory_entry/basic_metadata_types.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include "posix.hpp"
#include <cstdio>
#include <fcntl.h>
#include <string_view>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <utility>

std::string_view
directory_entry::basic_metadata_types::symbolic_link::
get_style() const noexcept
{
	return is_dangling
		? "0;4;31;1"
		: "0;4;36;1";
}

bool
directory_entry::basic_metadata_types::symbolic_link::
get_metadata(common_metadata_type&& common) noexcept
{
	common_metadata = std::move(common);
	
	int link_buffer_size = common_metadata.status.st_size + 1;

	try
	{
		point_to.resize(link_buffer_size);
	}
	catch (...)
	{
		posix::log_error_line("nls: failed to alloc a buffer");
		return false;
	}

	ssize_t written = readlinkat(
		common_metadata.directory_fd,
		common_metadata.name.data(),
		point_to.data(),
		common_metadata.status.st_size
	);

	if (written < 0)
	{
		posix::log_error_line("nls: failed to read link");
		return false;
	}

	point_to[written] = '\0';

	is_dangling = (faccessat(common_metadata.directory_fd, point_to.data(), F_OK, 0) != 0);
	
	return true;
}

void
directory_entry::basic_metadata_types::symbolic_link::
print_unique_metadata() const noexcept
{
	std::printf(" -> %s", point_to.c_str());
}
