#include <fstream>
#include <cmath>
#include <TJF.h>
#include "Handler.h"
#include "Enums.h"
#include "World.h"
#include <iostream>
using json = nlohmann::json;
int main()
{
	std::ifstream fstream("config.json");
	json j = json::parse(fstream);
	NetworkConfig config = {};
	int networkThreadCnt = j["networkThreadCnt"];
	int threadPoolCnt = j["threadPoolCnt"];
	int fps = j["fps"];
	j["server"].get_to(config);

	TJF::addNetwork((int)NetworkID::SERVER, config, new Handler());
	/*World::setFPS(fps);
	TJFEvent evt = {};
	evt.timerEvt = (int)TimerEvent::UPDATE_WORLD;
	TJF::addEvent((int)NetworkID::SERVER, evt);*/
	TJF::run(networkThreadCnt, threadPoolCnt);

	return 0;
}