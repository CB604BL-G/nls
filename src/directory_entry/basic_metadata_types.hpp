#pragma once

#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

namespace directory_entry::basic_metadata_types
{
	struct regular_file
	{
		bool is_executable;

		std::string_view get_style() const noexcept;

		[[nodiscard]]
		bool get_metadata(
			std::string_view directory_path,
			std::string_view entry_name) noexcept;
	};

	struct directory
	{
		std::string_view get_style() const noexcept;
		[[nodiscard]] bool get_metadata(...) noexcept;
	};

	struct symbolic_link
	{
		std::string point_to;
		bool is_dangling;

		std::string_view get_style() const noexcept;

		[[nodiscard]]
		bool get_metadata(
			std::string_view directory_path,
			std::string_view entry_name) noexcept;
	};

	struct block_special_file
	{
		std::string_view get_style() const noexcept;
		[[nodiscard]] bool get_metadata(...) noexcept;
	};

	struct character_special_file
	{
		std::string_view get_style() const noexcept;
		[[nodiscard]] bool get_metadata(...) noexcept;
	};

	//FIFO
	struct named_pipe
	{
		std::string_view get_style() const noexcept;
		[[nodiscard]] bool get_metadata(...) noexcept;
	};

	//System Expansion
	struct socket
	{
		std::string_view get_style() const noexcept;
		[[nodiscard]] bool get_metadata(...) noexcept;
	};
}

namespace directory_entry
{
	template<typename T>
	concept metadata_concept =
	requires (const T& entry_metadata)
	{
		{ entry_metadata.get_style() } -> std::same_as<std::string_view>;
	} and
	requires (T& entry_metadata, std::string_view directory_path, std::string_view entry_name)
	{
		{ entry_metadata.get_metadata(directory_path, entry_name) } -> std::same_as<bool>;
	};

	template<metadata_concept... EMT>
	requires (sizeof...(EMT) > 0)
	using metadata_storage_base_type =
		std::optional<std::variant<EMT...>>;

	using metadata_storage_type =
		metadata_storage_base_type<
			basic_metadata_types::regular_file,
			basic_metadata_types::directory,
			basic_metadata_types::symbolic_link,
			basic_metadata_types::block_special_file,
			basic_metadata_types::character_special_file,
			basic_metadata_types::named_pipe,
			basic_metadata_types::socket
		>;
}

