#include "World.h"
#include "Enums.h"
#include <TJF.h>

static std::chrono::milliseconds s_dt = std::chrono::milliseconds(0);

void World::setFPS(int fps)
{
	std::chrono::milliseconds(1000 / fps);
}
const std::chrono::milliseconds& World::dt()
{
	return s_dt;
}
void World::update(const boost::system::error_code& err)
{
	if (err) return;
}