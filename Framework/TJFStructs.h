#pragma once
#include <stdint.h>
#include <nlohmann/json.hpp>
#include "TJFEnums.h"
#pragma pack(push ,1)
struct PacketHeader
{
	uint16_t id;
	uint16_t size;
};
#pragma pack(pop)
struct TJFEvent
{
	TJFEvent() = default;
	TJFEvent(int serial, char* data) : evtType(TJFEventType::RECV_DATA) {}
	TJFEvent(TJFEventType evtType, int val) : evtType(evtType)
	{
		switch (evtType)
		{
		case TJFEventType::CONNECT: serial = val; break;
		case TJFEventType::DISCONNECT: serial = val; break;
		case TJFEventType::TIMER: timerEvt = val; break;
		}
	}
	int serial = 0;
	TJFEventType evtType;
	char* data = nullptr;
	int timerEvt = 0;
};
struct NetworkConfig
{
	std::string network;
	std::string ip;
	uint16_t port;
	int maxSession;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NetworkConfig, network, ip, port, maxSession)