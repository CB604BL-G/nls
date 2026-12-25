#pragma once

#include "directory_entry/common_metadata_type.hpp"
#include "nerd_icon/item_type.hpp"
#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

namespace directory_entry::basic_metadata_types
{	
	struct regular_file
	{
		common_metadata_type common_metadata;
		bool is_executable = false;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;

		[[nodiscard]]
		bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};

	struct directory
	{
		common_metadata_type common_metadata;
		
		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;
		[[nodiscard]] bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};

	struct symbolic_link
	{
		common_metadata_type common_metadata;

		std::string point_to = "";
		bool is_dangling = false;
		bool is_point_to_a_directory = false;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;

		[[nodiscard]]
		bool get_metadata(common_metadata_type&& status) noexcept;
		void print_unique_metadata() const noexcept;
	};

	struct block_special_file
	{
		common_metadata_type common_metadata;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;
		[[nodiscard]] bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};

	struct character_special_file
	{
		common_metadata_type common_metadata;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;
		[[nodiscard]] bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};

	//FIFO
	struct named_pipe
	{
		common_metadata_type common_metadata;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;
		[[nodiscard]] bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};

	//System Expansion
	struct socket
	{
		common_metadata_type common_metadata;

		std::string_view get_style() const noexcept;
		const nerd_icon::item_type& get_icon() const noexcept;
		[[nodiscard]] bool get_metadata(common_metadata_type&&) noexcept;
		void print_unique_metadata() const noexcept;
	};
}

namespace directory_entry
{
	template<typename T>
	concept metadata_concept =
	requires (const T& entry_metadata)
	{
		{ entry_metadata.get_style() } -> std::same_as<std::string_view>;
		{ entry_metadata.get_icon() } -> std::same_as<const nerd_icon::item_type&>;
		{ entry_metadata.print_unique_metadata() };
	} and
	requires (
		T& entry_metadata,
		common_metadata_type&& common_metadata)
	{
		{ entry_metadata.get_metadata(std::move(common_metadata)) } -> std::same_as<bool>;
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

