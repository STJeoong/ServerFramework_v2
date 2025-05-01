#include <TJF.h>

class Handler : public IEventHandler
{
public:
	virtual void handleConnect(int serial) override
	{
	}
	virtual void handleDisconnect(int serial) override
	{
	}
	virtual void handlePacket(int serial, char* data) override
	{
	}
	virtual void handleTimer(int timerEvt) override
	{
	}
};
#include <queue>
#include <vector>
#include <iostream>
#include <format>
int main()
{
	std::vector<int> v;
	FastVector<int> fv;
	{
		auto s = std::chrono::high_resolution_clock::now();
		for (int i = 0; i < 100000; ++i)
			fv.push_back(i);
		while (fv.size() > 0)
			fv.erase(0);
		auto e = std::chrono::high_resolution_clock::now();
		std::cout << std::format("{}\n", std::chrono::duration_cast<std::chrono::milliseconds>(e - s));
	}
	{
		auto s = std::chrono::high_resolution_clock::now();
		for (int i = 0; i < 100000; ++i)
			v.push_back(i);
		while (!v.empty())
			v.erase(v.begin());
		auto e = std::chrono::high_resolution_clock::now();
		std::cout << std::format("{}\n", std::chrono::duration_cast<std::chrono::milliseconds>(e - s));
	}
	/*NetworkConfig config = {};
	config.ip = "127.0.0.1";
	config.port = 9090;
	config.network = "client";
	TJF::addNetwork(0, config, new Handler());
	char* data = new char[sizeof(PacketHeader)];
	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);
	header->id = 0;
	header->size = 4;
	TJF::sendPacket(0, 0, data, sizeof(PacketHeader));
	TJF::run(1, 1);*/
	return 0;
}