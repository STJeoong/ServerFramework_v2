#pragma once
#include "TJFEventEnums.h"
#include "TJFCoroutine.h"
#include <memory>
struct TJFEvent
{
	TJFEventType evtType;
	int serial = 0;
	char* data = nullptr;
	int timerEvt = 0;
	CoHandle handle;
	std::weak_ptr<ITaskProcessible> processor;
};