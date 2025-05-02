#pragma once
#include <functional>
#include <boost/asio.hpp>
#include "TJFUtils.h"
#include "TJFNetwork.h"
#include "TJFMath.h"
#include "TJFEvent.h"

// tae jeong framework
class TJF
{
public:
	static void setNetwork(const NetworkConfig& config, IEventHandler* handler);
	static void sendPacket(int serial, char* data, int size);
	static void disconnect(int serial);
	static void addEvent(const TJFEvent& evt);
	static void addTimerEvent(int ms, const TJFEvent& evt);
	static void postJob(std::function<void()> job);
	static void postJobTimer(int ms, std::function<void(const boost::system::error_code&)> job);
	static void run(int threadCnt, int threadPoolCnt);
	static void terminate();
};