#include "directory_entry/common_metadata_type.hpp"
#include "posix.hpp"
#include <linux/fcntl.h>
#include <string_view>
#include <sys/stat.h>

bool
directory_entry::common_metadata_type::
get_metadata(int dir_fd, std::string_view entry_name) noexcept
{
	if (dir_fd < 0)
	{
		posix::log_error_line("nls: invalid directory fd");
		return false;
	}

	try
	{
		name.assign(
			entry_name.data(),
			entry_name.length());
	}
	catch (...)
	{
		posix::log_error_line("nls: std::string went broken");
		return false;
	}

	directory_fd = dir_fd;

	int successful = fstatat(
		directory_fd,
		name.c_str(),
		&status,
		AT_SYMLINK_NOFOLLOW
	);

	if (successful < 0)
	{
		posix::log_error_line("nls: failed to get status of directory entry");
		return false;
	}
	
	return true;
}
