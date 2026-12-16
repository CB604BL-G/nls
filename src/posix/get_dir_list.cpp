#include "nothrow_stl/vector.hpp"
#include "posix.hpp"
#include <cstddef>
#include <dirent.h>
#include <string_view>

class posix_dir_raii
{
private:
	DIR* dir;

	void close() noexcept
	{
		if (dir != nullptr)
			closedir(dir);
	}

public:
	posix_dir_raii() noexcept = delete;
	posix_dir_raii(const posix_dir_raii&) = delete;
	posix_dir_raii& operator=(const posix_dir_raii&) = delete;

	posix_dir_raii(std::string_view path) noexcept:
		dir(opendir(path.data()))
	{}

	posix_dir_raii(posix_dir_raii&& other) noexcept:
		dir(other.dir)
	{
		other.dir = nullptr;
	}

	posix_dir_raii& operator=(posix_dir_raii&& other) noexcept
	{
		if (this == &other) return *this;
		close();
		dir = other.dir;
		other.dir = nullptr;
		return *this;
	}

	bool is_failed() const noexcept { return dir == nullptr; }

	DIR* operator*() noexcept { return dir; }
	
	~posix_dir_raii() noexcept
	{
		close();
	}
};

bool posix::get_dir_list(
	nothrow_stl::vector<dir_member_type> &save_to,
	std::string_view path) noexcept
{
	posix_dir_raii dir = path;
	if (dir.is_failed())
	{
		log_error_line("nls: failed to open the directory");
		return false;
	}

	save_to.clear();
	if (not save_to.reserve(512))
	{
		log_error_line("nls: failed to pre-allocated memory");
		return false;
	}
	
	while (true)
	{
		errno = 0;
		dirent* entry = readdir(*dir);
		if (entry == nullptr)
		{
			if (errno != 0)
			{
				save_to.clear();
				log_error_line("nls: failed to read the directory");
				return false;
			}
			break;
		}

		if (not save_to.emplace_back(dir_member_type{
			.name = entry->d_name,
			.should_be_hidden = (entry->d_name[0] == '.')}))
		{
			log_error_line("nls: failed to append a path info");
			save_to.clear();
			return false;
		}
	}

	return true;
}
