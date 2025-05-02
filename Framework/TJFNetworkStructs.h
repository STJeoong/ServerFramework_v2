#pragma once
#include <nlohmann/json.hpp>
#pragma pack(push ,1)
struct PacketHeader
{
	uint16_t id;
	uint16_t size;
};
#pragma pack(pop)
struct NetworkConfig
{
	std::string network;
	std::string ip;
	uint16_t port;
	int maxSession;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NetworkConfig, network, ip, port, maxSession)