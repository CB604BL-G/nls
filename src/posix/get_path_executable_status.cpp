#include "posix.hpp"
#include <fcntl.h>
#include <sys/stat.h>

bool posix::get_path_executable_status(
	bool& is_executable,
	std::string_view dir_path,
	std::string_view member_name) noexcept
{
	dir_fd dirfd{dir_path};
	if (not dirfd)
	{
		log_error_line("nls: failed to open a directory");
		return false;
	}

	struct stat st;
	if (
		fstatat(
			dirfd.value,
			member_name.data(),
			&st,
			AT_SYMLINK_NOFOLLOW
		) < 0)
	{
		log_error_line("nls: failed to get path category");
		return false;
	}

	is_executable =
		(S_ISREG(st.st_mode) and
		(st.st_mode & (S_IXUSR|S_IXGRP|S_IXOTH)));

	return true;
}
