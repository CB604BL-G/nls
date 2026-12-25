#include "directory_entry/basic_metadata_types.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include "global_configs.hpp"
#include "nerd_icon/item_type.hpp"
#include "posix.hpp"
#include "printer_type.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <fcntl.h>
#include <linux/fcntl.h>
#include <linux/stat.h>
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

const nerd_icon::item_type&
directory_entry::basic_metadata_types::symbolic_link::
get_icon() const noexcept
{
	return
		is_dangling
		? nerd_icon::symbolic_link_dangling
		: (is_point_to_a_directory
			? nerd_icon::symbolic_link_to_directory_default
			: nerd_icon::symbolic_link_to_other_default);
}

bool
directory_entry::basic_metadata_types::symbolic_link::
get_metadata(common_metadata_type&& common) noexcept
{
	common_metadata = std::move(common);
	
	std::size_t link_buffer_size =
		(common_metadata.status.st_size > 0)
		? common_metadata.status.st_size + 1
		: 4096;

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
		link_buffer_size - 1
	);

	if (written < 0)
	{
		posix::log_error_line("nls: failed to read link");
		fprintf(stderr, "errno: %d, entry: %.*s\n",
		errno, static_cast<int>(common_metadata.name.length()),
		common_metadata.name.data());
		return false;
	}

	point_to[written] = '\0';

	is_dangling = (faccessat(common_metadata.directory_fd, point_to.data(), F_OK, 0) != 0);

	if (not is_dangling)
	{
		status_type point_to_status;
		int successful = fstatat(
			common_metadata.directory_fd,
			point_to.data(),
			&point_to_status,
			AT_SYMLINK_NOFOLLOW
		);
		if (successful < 0)
		{
			posix::log_error_line("nls: failed to get status of path");
			return false;
		}

		is_point_to_a_directory = S_ISDIR(point_to_status.st_mode);
	}
	
	return true;
}

void
directory_entry::basic_metadata_types::symbolic_link::
print_unique_metadata() const noexcept
{
	if (not get_global_configs().hide_symlink_point_to)
	{
		auto& printer = printer_type::get_instance();
		printer.print_strings(" -> ");
		printer.print_path("0", point_to);
	}
}
