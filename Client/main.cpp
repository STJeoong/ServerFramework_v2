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
	{
		auto s = std::chrono::high_resolution_clock::now();
		std::vector<int> v(1, 1);
		int* raw = v.data();
		for (int i = 0; i < 100000000; ++i)
			raw[0] = i;
		auto e = std::chrono::high_resolution_clock::now();
		std::cout << std::format("{}\n", std::chrono::duration_cast<std::chrono::milliseconds>(e - s));
	}
	{
		auto s = std::chrono::high_resolution_clock::now();
		FastVector<int> v(1, 1);
		int* raw = v.raw();
		for (int i = 0; i < 100000000; ++i)
			raw[0] = i;
		auto e = std::chrono::high_resolution_clock::now();
		std::cout << std::format("{}\n", std::chrono::duration_cast<std::chrono::milliseconds>(e - s));
	}
	{
		auto s = std::chrono::high_resolution_clock::now();
		int v[10];
		for (int i = 0; i < 100000000; ++i)
			v[0] = i;
		auto e = std::chrono::high_resolution_clock::now();
		std::cout << std::format("{}\n", std::chrono::duration_cast<std::chrono::milliseconds>(e - s));
	}
	/*NetworkConfig config = {};
	config.ip = "127.0.0.1";
	config.port = 9090;
	config.network = "client";
	TJF::setNetwork(config, new Handler());
	char* data = new char[sizeof(PacketHeader)];
	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);
	header->id = 0;
	header->size = 4;
	TJF::sendPacket(0, data, sizeof(PacketHeader));
	TJF::run(1, 1);*/
	return 0;
}