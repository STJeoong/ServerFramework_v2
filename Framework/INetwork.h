#pragma once
class INetwork
{
public:
	virtual ~INetwork() = default;
	virtual void send(int serial, char* data, int size) = 0;
	virtual void disconnect(int serial) = 0;
	virtual void handleDisconnect(int serial) = 0;
};