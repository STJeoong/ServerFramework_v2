#pragma once
#include <boost/asio.hpp>
#include "Network.h"

class Session;
class TCPClient : public Network
{
public:
	TCPClient(int netId, boost::asio::io_context& context, const std::string& ip, uint16_t port);
	// I_Network을(를) 통해 상속됨
	virtual void send(int serial, char* data, int size) override;
	virtual void disconnect(int serial) override;
	virtual void handleDisconnect(int serial) override;
private:

	boost::asio::io_context& _context;
	Session* _session = nullptr;
};