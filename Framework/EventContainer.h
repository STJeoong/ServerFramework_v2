#pragma once
#include <mutex>
#include <queue>
#include <condition_variable>
#include "TJF.h"

class EventContainer
{
public:
	void push(const TJFEvent& evt);
	TJFEvent pop();
private:

	std::queue<TJFEvent> _q;
	std::mutex _mtx;
	std::condition_variable _cv;
};