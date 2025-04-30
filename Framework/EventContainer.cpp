#include "pch.h"
#include "EventContainer.h"

#pragma region public
void EventContainer::push(std::pair<int, TJFEvent> evt)
{
	std::lock_guard<std::mutex> lock(_mtx);
	_q.push(evt);
	_cv.notify_one();
}
std::pair<int, TJFEvent> EventContainer::pop()
{
	std::unique_lock<std::mutex> lock(_mtx);
	_cv.wait(lock, [this] { return !_q.empty(); });
	std::pair<int, TJFEvent> ret = _q.front();
	_q.pop();
	return ret;
}
#pragma endregion