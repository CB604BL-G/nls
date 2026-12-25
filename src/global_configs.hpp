#pragma once

#include <type_traits>

struct global_configs
{
	bool is_tty_mode = true;
	bool hide_symlink_point_to = false;
};

global_configs& get_global_configs() noexcept;

static_assert(std::is_nothrow_default_constructible_v<global_configs>);
