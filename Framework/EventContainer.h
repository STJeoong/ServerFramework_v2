#pragma once
#include <mutex>
#include <queue>
#include <condition_variable>
#include "TJF.h"

class EventContainer
{
public:
	void push(std::pair<int, TJFEvent> evt);
	std::pair<int, TJFEvent> pop();
private:

	std::queue<std::pair<int, TJFEvent>> _q;
	std::mutex _mtx;
	std::condition_variable _cv;
};