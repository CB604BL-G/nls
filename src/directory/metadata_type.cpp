#include "directory/metadata_type.hpp"
#include "nothrow_stl/vector.hpp"
#include "posix.hpp"
#include <cerrno>
#include <cstdio>
#include <dirent.h>
#include <memory>
#include <string_view>
#include <sys/stat.h>

bool
directory::metadata_type::get_metadata(std::string_view directory_path) noexcept
{
	self_path = directory_path;
	
	struct dir_deleter
	{
		void operator()(DIR* ptr) const noexcept
		{
			closedir(ptr);
		}
	};
	
	std::unique_ptr<DIR, dir_deleter> dir{opendir(directory_path.data())};
	if (not dir)
	{
		posix::log_error_line("nls: failed to open the directory");
		return false;
	}

	int directory_fd = dirfd(dir.get());
	if (directory_fd < 0)
	{
		posix::log_error_line("nls: failed to get fd of directory");
		return false;
	}

	struct defer
	{
		decltype(entries)* ref;
		bool should_clear = true;
		
		defer(decltype(entries)& vec) noexcept:
			ref(&vec)
		{}

		~defer() noexcept
		{
			if (should_clear)
				ref->clear();
		}
	};

	defer vec_defer{entries};
	
	if (not entries.reserve(512))
	{
		posix::log_error_line("nls: failed to pre-allocated memory");
		return false;
	}
	
	while (true)
	{
		errno = 0;
		dirent* entry = readdir(dir.get());

		if (not entry)
		{
			if (errno != 0)
			{
				posix::log_error_line("nls: failed to read the directory");
				return false;
			}
			break;
		}

		if (not entries.emplace_back())
		{
			posix::log_error_line("nls: std::vector went broken");
			return false;
		}

		if (not entries.back().get_metadata(
				directory_fd, entry->d_name))
			return false;
	}

	vec_defer.should_clear = false;
	return true;
}

void directory::metadata_type::print_self(bool print_header, bool is_last) const noexcept
{
	if (print_header)
		std::printf("%.*s:\n",
			static_cast<int>(self_path.length()),
			self_path.data());
	
	for (const auto& entry : entries)
		entry.print_self();

	if (not is_last and print_header) std::puts("");
}
