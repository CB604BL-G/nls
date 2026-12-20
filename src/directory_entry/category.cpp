#include "directory_entry/category.hpp"
#include "file_descriptor_of_directory.hpp"
#include "posix.hpp"
#include <linux/stat.h>
#include <sys/stat.h>

bool directory_entry::get_category(
	category& result,
	std::string_view directory_path,
	std::string_view entry_name) noexcept
{
	file_descriptor_of_directory directory_fd{directory_path};
	if (not directory_fd)
	{
		posix::log_error_line("nls: failed to open a directory");
		return false;
	}

	struct stat entry_status;
	
	int successful = fstatat(
		directory_fd.descriptor(),
		entry_name.data(),
		&entry_status,
		AT_SYMLINK_NOFOLLOW);

	if (successful < 0)
	{
		posix::log_error_line("nls: failed to get path category");
		return false;
	}

	if (S_ISREG(entry_status.st_mode))
		result = category::regular_file;
	
	else if (S_ISDIR(entry_status.st_mode))
		result = category::directory;
	
	else if (S_ISLNK(entry_status.st_mode))
		result = category::symbolic_link;

	else if (S_ISBLK(entry_status.st_mode))
		result = category::block_special_file;

	else if (S_ISCHR(entry_status.st_mode))
		result = category::character_special_file;

	else if (S_ISFIFO(entry_status.st_mode))
		result = category::named_pipe;
	
	else if (S_ISSOCK(entry_status.st_mode))
		result = category::socket;
	
	else
	{
		posix::log_error_line("nls: unsupported path category");
		return false;
	}

	return true;
}
