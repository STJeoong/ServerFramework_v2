#include <fstream>
#include <S_NetworkConfig.h>
#include <TJF.h>
#include <I_EventHandler.h>
#include <map>

class Handler : public I_EventHandler
{
public:
	// I_EventHandler을(를) 통해 상속됨
	virtual void handleConnect(int serial) override
	{
	}
	virtual void handleDisconnect(int serial) override
	{
	}
	virtual void handlePacket(int serial, char* data) override
	{
	}
	virtual void handleTimer(int serial, int timerEvt) override
	{
	}
};
using json = nlohmann::json;
int main()
{
	std::ifstream fstream("config.json");
	json j = json::parse(fstream);
	S_NetworkConfig config = {};
	int threadCnt = j["threadCnt"];
	j["client"].get_to(config);


	TJF::addNetwork(config, new Handler());
	TJF::run(threadCnt);

	return 0;
}