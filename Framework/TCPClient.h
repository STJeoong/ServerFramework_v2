#pragma once
#include <boost/asio.hpp>
#include "TJFInterfaces.h"

class Session;
class TCPClient : public INetwork
{
public:
	TCPClient(boost::asio::io_context& context, const std::string& ip, uint16_t port);
	// INetwork을(를) 통해 상속됨
	virtual void send(int serial, char* data, int size) override;
	virtual void disconnect(int serial) override;
	virtual void handleDisconnect(int serial) override;
private:

	boost::asio::io_context& _context;
	Session* _session = nullptr;
};