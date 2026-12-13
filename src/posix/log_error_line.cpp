#include "posix.hpp"
#include <cstdio>

void posix::log_error_line(std::string_view msg) noexcept
{
	fprintf(stderr, "%.*s\n",
		static_cast<int>(msg.size()),
		msg.data());
}
