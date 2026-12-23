#pragma once

#include <string_view>

namespace posix
{	
	void log_error_line(std::string_view msg) noexcept;
}
