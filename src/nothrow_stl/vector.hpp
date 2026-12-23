#pragma once

#include <concepts>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace nothrow_stl
{
	template<typename T, typename Alloc = std::allocator<T>>
	class vector
	{
	private:
		using storage_type = std::vector<T, Alloc>;
		storage_type storage;
		using reference = storage_type::reference;
		using iterator = storage_type::iterator;
		using const_iterator = storage_type::const_iterator;
		using size_type = storage_type::size_type;

	public:
		//所有特殊成员均保持默认
		[[nodiscard]]
		bool push_back(const T& value) noexcept
		requires std::copy_constructible<T>
		{
			try
			{
				storage.push_back(value);
			}
			catch (...)
			{
				return false;
			}
			return true;
		}

		[[nodiscard]]
		bool push_back(T&& value) noexcept
		requires std::move_constructible<T>
		{
			try
			{
				storage.push_back(std::move(value));
			}
			catch (...)
			{
				return false;
			}
			return true;
		}

		template<typename... Args>
		requires std::constructible_from<T, Args...>
		[[nodiscard]]
		bool emplace_back(Args&&... args) noexcept
		{
			try
			{
				storage.emplace_back(std::forward<Args>(args)...);
			}
			catch (...)
			{
				return false;
			}
			return true;
		}

		[[nodiscard]]
		bool reserve(size_type size) noexcept
		{
			try
			{
				storage.reserve(size);
			}
			catch (...)
			{
				return false;
			}
			return true;
		}

		[[nodiscard]]
		reference operator[](size_type index) noexcept
		{
			return storage[index];
		}

		[[nodiscard]]
		bool is_empty() const noexcept { return storage.empty(); }
		[[nodiscard]]
		size_type get_size() const noexcept { return storage.size(); }

		reference back() noexcept { return storage.back(); }

		iterator begin() noexcept { return storage.begin(); }
		iterator end() noexcept { return storage.end(); }
		const_iterator begin() const noexcept { return storage.begin(); }
		const_iterator end() const noexcept { return storage.end(); }

		void clear() noexcept { storage.clear(); }
	};
}
