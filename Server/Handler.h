#pragma once
#include <TJFInterfaces.h>
class Handler : public IEventHandler
{
public:
	// IEventHandler을(를) 통해 상속됨
	virtual void handleConnect(int serial) override;
	virtual void handleDisconnect(int serial) override;
	virtual void handlePacket(int serial, char* data) override;
	virtual void handleTimer(int timerEvt) override;
};