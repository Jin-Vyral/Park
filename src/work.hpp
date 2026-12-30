// Park - Parallel Algorithm Resource Kit
//
// Licensed under the MIT License (see LICENSE)
//
// work.hpp - simple jobs

#pragma once

#include <cstdint>
#include <thread>
#include <vector>

namespace park
{

	struct work
	{
		work() = delete;
		work(const uint32_t count)
			: _count(count)
		{
			_threads.reserve(count);
		}

		template<typename T_Func>
		void run(T_Func&& func)
		{
			_threads.clear();
			for(uint32_t i = 0; i < _count; ++i)
				_threads.emplace_back(func);
		}

		void wait()
		{
			for(auto& t : _threads)
			{
				if(t.joinable())
					t.join();
			}
		}

	protected:
		std::vector<std::thread> _threads;
		uint32_t _count{ 0 };
	};

}
