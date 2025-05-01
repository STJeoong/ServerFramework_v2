#pragma once
#include <functional>
#include <boost/asio.hpp>
#include "TJFEnums.h"
#include "TJFStructs.h"
#include "TJFUtils.h"
#include "TJFInterfaces.h"

class IEventHandler;

// tae jeong framework
class TJF
{
public:
	static bool addNetwork(int netId, const NetworkConfig& config, IEventHandler* handler);
	static void sendPacket(int netId, int serial, char* data, int size);
	static void disconnect(int netId, int serial);
	static void addEvent(int netId, TJFEvent evt);
	static void addTimerEvent(int ms, int timerEvt);
	static void postJob(std::function<void()> job);
	static void postJobTimer(int ms, std::function<void(const boost::system::error_code&)> job);
	static void run(int threadCnt, int threadPoolCnt);
	static void terminate();
};