#include "directory_entry/metadata_type.hpp"
#include "directory_entry/basic_metadata_types.hpp"
#include "directory_entry/category.hpp"
#include "directory_entry/common_metadata_type.hpp"
#include "global_configs.hpp"
#include "nerd_icon/item_type.hpp"
#include "printer_type.hpp"
#include <fcntl.h>
#include <string_view>
#include <sys/stat.h>
#include <utility>
#include <variant>

bool
directory_entry::metadata_type::
has_metadata() const noexcept
{
	return storage.has_value();
}

bool
directory_entry::metadata_type::get_metadata(
	int directory_fd,
	std::string_view entry_name) noexcept
{
	common_metadata_type common_metadata;
	if (not common_metadata.get_metadata(directory_fd, entry_name))
		return false;
		
	category entry_category;
	if (not get_category(entry_category, common_metadata.status))
		return false;

	switch (entry_category)
	{
	case category::regular_file:
		storage = basic_metadata_types::regular_file{};
		break;

	case category::directory:
		storage = basic_metadata_types::directory{};
		break;

	case category::symbolic_link:
		storage = basic_metadata_types::symbolic_link{};
		break;

	case category::block_special_file:
		storage = basic_metadata_types::block_special_file{};
		break;
	
	case category::character_special_file:
		storage = basic_metadata_types::character_special_file{};
		break;

	case category::named_pipe:
		storage = basic_metadata_types::named_pipe{};
		break;
	
	case category::socket:
		storage = basic_metadata_types::socket{};
		break;
	}

	if (
		not std::visit(
			[&](auto& metadata) noexcept -> bool
			{
				return metadata.get_metadata(std::move(common_metadata));
			}, *storage))
		return false;

	return true;
}

const directory_entry::common_metadata_type&
directory_entry::metadata_type::get_common_metadata() const noexcept
{
	return std::visit(
		[](const auto& metadata) -> const common_metadata_type&
		{
			return metadata.common_metadata;
		}, *storage
	);
}

void
directory_entry::metadata_type::
print_self() const noexcept
{
	if (not has_metadata()) return;

	const nerd_icon::item_type& icon = std::visit(
		[](const auto& entry) noexcept -> const nerd_icon::item_type&
		{
			return entry.get_icon();
		}, *storage
	);
	
	std::string_view style = std::visit(
		[](auto& entry) noexcept -> std::string_view
		{
			return entry.get_style();
		}, *storage);

	auto& printer = printer_type::get_instance();

	if (get_global_configs().is_tty_mode)
		printer.print_strings("\033[0;1;38;2;", icon.color, "m", icon.icon, " ");
	else
		printer.print_strings(icon.icon, " ");
	
	printer.print_path(style, get_common_metadata().name);

	std::visit(
		[](const auto& entry)
		{
			entry.print_unique_metadata();
		},
		*storage);

	printer.new_line();
}
