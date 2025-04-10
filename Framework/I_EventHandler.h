#pragma once

class I_EventHandler
{
public:
	virtual ~I_EventHandler() = default;
	virtual void handleConnect(int serial) = 0;
	virtual void handleDisconnect(int serial) = 0;
	virtual void handlePacket(int serial, char* data) = 0;
	virtual void handleTimer(int timerEvt) = 0;
};