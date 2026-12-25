#include "printer_type.hpp"
#include "global_configs.hpp"
#include <cstdio>
#include <string_view>

void printer_type::init() noexcept
{
	auto& instance = get_instance();
}

printer_type& printer_type::get_instance() noexcept
{
	static printer_type printer;
	return printer;
}

void printer_type::print_path(
	std::string_view style,
	std::string_view path
) const noexcept
{
	if (get_global_configs().is_tty_mode)
		std::printf(
			"\033[0;%.*sm",
			static_cast<int>(style.length()),
			style.data());

	std::printf("%.*s",
		static_cast<int>(path.length()),
		path.data());

	if (get_global_configs().is_tty_mode)
		std::printf("\033[0m");
}

void printer_type::new_line() const noexcept
{
	std::puts("");
}

void printer_type::flush() const noexcept
{
	fflush(stdout);
}

bool printer_type::is_good() const noexcept
{
	return not ferror(stdout);
}
