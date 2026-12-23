#include "directory_entry/category.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include "posix.hpp"
#include <linux/stat.h>
#include <sys/stat.h>

bool directory_entry::get_category(
	category& result,
	const status_type& status) noexcept
{
	if (S_ISREG(status.st_mode))
		result = category::regular_file;
	
	else if (S_ISDIR(status.st_mode))
		result = category::directory;
	
	else if (S_ISLNK(status.st_mode))
		result = category::symbolic_link;

	else if (S_ISBLK(status.st_mode))
		result = category::block_special_file;

	else if (S_ISCHR(status.st_mode))
		result = category::character_special_file;

	else if (S_ISFIFO(status.st_mode))
		result = category::named_pipe;
	
	else if (S_ISSOCK(status.st_mode))
		result = category::socket;
	
	else
	{
		posix::log_error_line("nls: unsupported path category or struct stat is broken");
		return false;
	}

	return true;
}
