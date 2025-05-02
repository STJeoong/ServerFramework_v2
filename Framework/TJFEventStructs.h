#pragma once
#include "TJFEventEnums.h"
struct TJFEvent
{
	TJFEventType evtType;
	int serial = 0;
	char* data = nullptr;
	int timerEvt = 0;
};