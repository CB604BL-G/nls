#pragma once

#include <concepts>
#include <cstdio>
#include <string_view>
class printer_type
{
public:
	static void init() noexcept;
	static printer_type& get_instance()	noexcept;

	template<typename... S>
	requires (std::convertible_to<S, std::string_view> and ...)
	void print_strings(S&&... str) const noexcept
	{
		auto puter = [](std::string_view str)
		{
			std::printf("%.*s",
				static_cast<int>(str.length()),
				str.data());
		};

		(puter(str), ...);
	}

	void print_path(
		std::string_view style,
		std::string_view path) const noexcept;

	void new_line() const noexcept;

	void flush() const noexcept;
	bool is_good() const noexcept;
};
