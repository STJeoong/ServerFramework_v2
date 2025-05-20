#pragma once
#include <google/protobuf/type.pb.h>
#include <IEventHandler.h>
#include <boost/asio.hpp>
#include <TJF.h>
#include "protocol.pb.h"
#include "HandlerStructs.h"
#include "HandlerEnums.h"

class Hero;
class Handler : public IEventHandler
{
public:
	Handler(const WorldConfig& config);
	// IEventHandler을(를) 통해 상속됨
	virtual void handleConnect(int serial) override;
	virtual void handleConnectFail() override {}
	virtual void handleDisconnect(int serial) override;
	virtual void handlePacket(int serial, char* data) override;
	virtual void handleTimer(int timerEvt) override;
	virtual void handleTerminate() override;
private:
	void setTimer(boost::asio::steady_timer& timer, const std::chrono::milliseconds& ms, int timerEvt);

	WorldConfig _config;
	std::chrono::system_clock::time_point _last;
	Map _map;
	std::vector<std::shared_ptr<Hero>> _heros;
};