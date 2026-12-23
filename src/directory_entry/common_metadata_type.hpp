#pragma once

#include <string>
#include <string_view>
#include <sys/stat.h>

namespace directory_entry
{
	using status_type = struct stat;

	struct common_metadata_type
	{
		status_type status;
		std::string name = "";
		//这玩意只在元数据获取期间有效
		int directory_fd = -1;

		[[nodiscard]]
		bool get_metadata(int, std::string_view) noexcept;
	};
}
