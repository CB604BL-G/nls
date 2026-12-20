#include "posix.hpp"
#include <fcntl.h>
#include <linux/stat.h>
#include <string_view>
#include <sys/stat.h>
#include <unistd.h>

bool posix::get_path_category(
	path_category& category_result,
	std::string_view dir_path,
	std::string_view member) noexcept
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
			member.data(),
			&st,
			AT_SYMLINK_NOFOLLOW
		) < 0)
	{
		log_error_line("nls: failed to get path category");
		return false;
	}

	if (S_ISLNK(st.st_mode))
		category_result = path_category::symlink;
	else if (S_ISDIR(st.st_mode))
		category_result = path_category::directory;
	else if (S_ISREG(st.st_mode))
		category_result = path_category::regular;
	else if (S_ISSOCK(st.st_mode))
		category_result = path_category::socket;
	else
	{
		log_error_line("nls: unsupported path category");
		return false;
	}
	
	return true;
}
