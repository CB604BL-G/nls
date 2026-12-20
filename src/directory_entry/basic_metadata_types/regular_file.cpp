#include "directory_entry/basic_metadata_types.hpp"
#include "file_descriptor_of_directory.hpp"
#include "posix.hpp"
#include <fcntl.h>
#include <string_view>
#include <sys/stat.h>

std::string_view
directory_entry::basic_metadata_types::regular_file::
get_style() const noexcept
{
	return is_executable
		? "\033[0;32;1m"
		: "";
}

bool
directory_entry::basic_metadata_types::regular_file::
get_metadata(std::string_view directory_path, std::string_view entry_name) noexcept
{
	file_descriptor_of_directory dirfd{directory_path};
	if (not dirfd)
	{
		posix::log_error_line("nls: failed to open a directory");
		return false;
	}

	struct stat file_status;
	int successful = fstatat(
		dirfd.descriptor(),
		entry_name.data(),
		&file_status,
		AT_SYMLINK_NOFOLLOW
	);

	if (successful < 0)
	{
		posix::log_error_line("nls: failed to get path status");
		return false;
	}

	is_executable =
		(S_ISREG(file_status.st_mode) and
		(file_status.st_mode & (S_IXUSR|S_IXGRP|S_IXOTH)));

	return true;
}
