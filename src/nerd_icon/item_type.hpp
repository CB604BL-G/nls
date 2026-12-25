#pragma once

#include <string_view>

namespace nerd_icon
{
	struct item_type
	{
		std::string_view icon = "";
		std::string_view color = "0;0;0";
	};

	inline constexpr item_type regular_file_default
		{"\uf15b", "205;214;244"};

	inline constexpr item_type regular_file_executable_default
		{"\uf489", "166;227;161"};

	inline constexpr item_type directory_default
		{"\uf4d3", "137;180;250"};

	inline constexpr item_type symbolic_link_to_directory_default
		{"\uf482", "148;226;213"};

	inline constexpr item_type symbolic_link_to_other_default
		{"\uf481", "116;199;236"};

	inline constexpr item_type symbolic_link_dangling
		{"\xF3\xB0\xA1\xAF", "243;139;168"};

	inline constexpr item_type block_special_file_default
		{"\xF3\xB0\x86\xA7", "249;226;175"};

	inline constexpr item_type character_special_file_default
		{"\xF3\xB0\x98\x9A", "250;179;135"};

	inline constexpr item_type named_pipe_default
		{"\xF3\xB0\x9F\xA6", "235;160;172"};

	inline constexpr item_type socket_default
		{"\xF3\xB0\x90\xA7", "203;166;247"};
}
