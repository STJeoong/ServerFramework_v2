#pragma once
#include <TJFNetworkStructs.h>
struct WorldConfig
{
	NetworkConfig netConfig;
	int fps;
	int netThreadCnt;
	int threadPoolCnt;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WorldConfig, netConfig, fps, netThreadCnt, threadPoolCnt)