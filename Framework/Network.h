#pragma once

class Network
{
public:
	Network(int netId) : _netId(netId) {}
	virtual ~Network() = default;
	virtual void send(int serial, char* data, int size) = 0;
	virtual void disconnect(int serial) = 0;
	virtual void handleDisconnect(int serial) = 0;
	int netId() const { return _netId; }
private:
	int _netId = -1;
};