#pragma once

#include <fcntl.h>
#include <string_view>
#include <unistd.h>

class file_descriptor_of_directory
{
private:
	int fd;

public:
	file_descriptor_of_directory(std::string_view path) noexcept:
		fd(open(path.data(), O_RDONLY | O_DIRECTORY | O_CLOEXEC))
	{}

	file_descriptor_of_directory(file_descriptor_of_directory&& other) noexcept:
		fd(other.fd)
	{
		other.fd = -1;
	}

	file_descriptor_of_directory& operator=(file_descriptor_of_directory&& other) noexcept
	{
		if (this == &other) return *this;

		close(fd);
		fd = other.fd;
		other.fd = -1;
		return *this;
	}

	explicit operator bool() const noexcept { return fd >= 0; }
	
	int descriptor() const noexcept { return fd; }

	~file_descriptor_of_directory() noexcept { close(fd); }

	file_descriptor_of_directory() = delete;
	file_descriptor_of_directory(const file_descriptor_of_directory&) = delete;
	file_descriptor_of_directory& operator=(const file_descriptor_of_directory&) = delete;
};
