#include "World.h"
#include "Enums.h"
#include <TJF.h>
#include "Map.h"
#include <vector>

static int s_dt = 0;
static std::vector<Map> s_maps;

void World::setFPS(int fps)
{
	s_dt = 1000 / fps;
}
void World::update()
{
	TJF::addTimerEvent(s_dt, (int)TimerEvent::UPDATE_WORLD);
	for (Map& map : s_maps)
		map.update(s_dt);
}