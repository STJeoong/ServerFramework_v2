#pragma once
class IEventHandler
{
public:
	virtual ~IEventHandler() = default;
	virtual void handleConnect(int serial) = 0;
	virtual void handleConnectFail() = 0;
	virtual void handleDisconnect(int serial) = 0;
	virtual void handlePacket(int serial, char* data) = 0;
	virtual void handleTimer(int timerEvt) = 0;
	virtual void handleTerminate() = 0;
};