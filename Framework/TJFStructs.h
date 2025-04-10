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
	int serial = 0;
	TJFEventType evtType;
	char* data = nullptr;
	int timerEvt = 0;
	TJFEvent() = default;
};
struct NetworkConfig
{
	std::string network;
	std::string ip;
	uint16_t port;
	int maxSession;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NetworkConfig, network, ip, port, maxSession)

struct NavMeshConfig
{
	float cellSize;
	float cellHeight;
	float agentMaxSlope;
	float agentHeight;
	float agentMaxClimb;
	float agentRadius;
	float edgeMaxLen;
	float edgeMaxError;
	float regionMinSize;
	float regionMergeSize;
	int vertsPerPoly;
	float detailSampleDist;
	float detailSampleMaxError;

	float walkableSlopeAngle;
	int walkableHeight;
	int walkableClimb;
	int walkableRadius;
	int maxEdgeLen;
	float maxSimplificationError;
	int minRegionArea;
	int mergeRegionArea;
	int maxVertsPerPoly;
	int width;
	int height;
};
