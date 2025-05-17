#pragma once
#include <functional>
#include <boost/asio.hpp>
#include <google/protobuf/type.pb.h>
#include "TJFUtils.h"
#include "TJFNetwork.h"
#include "TJFMath.h"
#include "TJFEvent.h"
#include "TJFCollision.h"
#include "NavMesh.h"
#include "Map.h"

// tae jeong framework
class TJF
{
public:
	static boost::asio::io_context& poolContext();
	static void setNetwork(const NetworkConfig& config, IEventHandler* handler);
	static const NetworkConfig& netConfig();
	static void sendPacket(int serial, int packetID, const google::protobuf::Message& message);
	static void sendPacket(int serial, int packetID);
	static void disconnect(int serial);
	static void addTimerEvt(int timerEvt);
	static void postJob(std::function<void()> job);
	static void run(int netThreadCnt, int threadPoolCnt);
	static void terminate();
};