#include "World.h"
#include "Enums.h"
#include <TJF.h>
#include <vector>

static int s_dt = 0;

void World::setFPS(int fps)
{
	s_dt = 1000 / fps;
}
void World::update()
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::TIMER;
	evt.timerEvt = static_cast<int>(TimerEvent::UPDATE_WORLD);
	TJF::addTimerEvent(s_dt, evt);
}