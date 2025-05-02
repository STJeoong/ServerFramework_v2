#pragma once
#include <functional>
#include <boost/asio.hpp>
#include <google/protobuf/type.pb.h>
#include "TJFUtils.h"
#include "TJFNetwork.h"
#include "TJFMath.h"
#include "TJFEvent.h"
#include "NavMesh.h"

// tae jeong framework
class TJF
{
public:
	static boost::asio::io_context& poolContext();
	static void setNetwork(const NetworkConfig& config, IEventHandler* handler);
	static void sendPacket(int serial, int packetID, const google::protobuf::Message& message);
	static void sendPacket(int serial, int packetID);
	static void disconnect(int serial);
	static void addEvent(const TJFEvent& evt);
	static void postJob(std::function<void()> job);
	static void run(int threadCnt, int threadPoolCnt);
	static void terminate();
};