// Park - Parallel Algorithm Resource Kit
//
// Licensed under the MIT License (see LICENSE)
//
// batch.hpp - simple batch jobs

#pragma once

#include <cstddef>
#include <cstdint>
#include <thread>
#include <vector>

namespace park
{

	struct batch
	{
		batch() = delete;
		batch(const uint32_t count)
			: _count(count)
		{
			_threads.reserve(count);
		}

		template<typename T_Func>
		void run(const uint32_t count, T_Func&& func)
		{
			_threads.clear();

			if(_count == 0)
				return;

			const size_t threads = _count;
			const size_t block = count / threads;
			const size_t extra = count % threads;
			size_t start = 0;
			size_t end = block;

			for(size_t i = 0; i < threads; ++i)
			{
				end += (i < extra);
				_threads.emplace_back(func, (uint32_t)start, (uint32_t)end);
				start = end;
				end = start + block;
			}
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
