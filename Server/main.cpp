#include <fstream>
#include <cmath>
//#include <TJF.h>
//#include <I_EventHandler.h>
//#include "Enums.h"
//#include "Handler.h"
//#include "World.h"
//using json = nlohmann::json;
int main()
{
	//FastMaxHeap<int> h1;
	//FastMaxHeap<int> h2 = h1;
	/*std::ifstream fstream("config.json");
	json j = json::parse(fstream);
	NetworkConfig config = {};
	int networkThreadCnt = j["networkThreadCnt"];
	int threadPoolCnt = j["threadPoolCnt"];
	int fps = j["fps"];
	j["server"].get_to(config);

	TJF::addNetwork((int)NetworkID::SERVER, config, new Handler());
	World::setFPS(fps);
	TJFEvent evt = {};
	evt.timerEvt = (int)TimerEvent::UPDATE_WORLD;
	TJF::addEvent((int)NetworkID::SERVER, evt);
	TJF::run(networkThreadCnt, threadPoolCnt);*/

	return 0;
}