#pragma once
#include <functional>
#include <coroutine>
struct CoPolicy
{
	std::suspend_never initial_suspend() { return {}; }
	std::suspend_never final_suspend() noexcept { return {}; }
	std::coroutine_handle<CoPolicy> get_return_object() { return std::coroutine_handle<CoPolicy>::from_promise(*this); }
	void return_void() {}
	void unhandled_exception() {}
};
using CoHandle = std::coroutine_handle<CoPolicy>;
namespace std
{
	template<>
	struct coroutine_traits<CoHandle>
	{
		using promise_type = CoPolicy;
	};
}

class ITaskProcessible
{
public:
	virtual ~ITaskProcessible() = default;
	virtual void push(CoHandle h) = 0;
};



template<typename T>
class Task
{
public:
	Task(std::weak_ptr<ITaskProcessible> processor, std::function<T()> job) : _processor(processor), _job(std::move(job)) {}
	bool await_ready() const noexcept { return false; }
	void await_suspend(CoHandle h) const noexcept;
	T await_resume() const noexcept { return _ret; }
private:
	std::weak_ptr<ITaskProcessible> _processor;
	std::function<T()> _job;
	T _ret;
};

template<typename T>
inline void Task<T>::await_suspend(CoHandle h) const noexcept
{
	//TJF::async([this]() { _ret = _job(); TJF::addCoroutine(h, _processor); });
}