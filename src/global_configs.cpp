#include "global_configs.hpp"

global_configs& get_global_configs() noexcept
{
	static global_configs configs;
	return configs;
}
