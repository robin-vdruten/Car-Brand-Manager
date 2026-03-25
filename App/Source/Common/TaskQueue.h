#pragma once

#include <queue>
#include <mutex>
#include <functional>
#include <future>
#include <memory>
#include <type_traits>
#include <utility>

class TaskQueue
{
public:
	// Still copyable target type
	using Task = std::function<void()>;

	template <typename F>
	void Submit(F&& f)
	{
		std::lock_guard<std::mutex> lock(m_Mutex);
		m_Queue.push(Task(std::forward<F>(f))); // move-only is fine
	}

	void Execute()
	{
		std::queue<Task> local;
		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			std::swap(local, m_Queue);
		}
		while (!local.empty()) {
			Task t = std::move(local.front());
			local.pop();
			t();
		}
	}

private:
	std::mutex m_Mutex;
	std::queue<Task> m_Queue;
};

// Singleton-style instance
inline TaskQueue s_TaskQueue;

// Run a callable on the main thread and wait for the result
template <typename F>
auto InvokeOnMainThread(F&& f) -> std::invoke_result_t<F>
{
	using R = std::invoke_result_t<F>;
	auto task = std::make_shared<std::packaged_task<R()>>(std::forward<F>(f));
	auto fut = task->get_future();
	s_TaskQueue.Submit([task]() { (*task)(); });
	return fut.get();
}