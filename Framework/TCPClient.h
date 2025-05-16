#pragma once
#include <boost/asio.hpp>
#include "INetwork.h"

class EventContainer;
class Session;
class TCPClient : public INetwork
{
public:
	TCPClient(boost::asio::io_context& context, EventContainer& container, const std::string& ip, uint16_t port);
	// INetwork을(를) 통해 상속됨
	virtual void send(int serial, char* data, int size) override;
	virtual void disconnect(int serial) override;
	virtual void handleDisconnect(int serial) override {}
private:

	boost::asio::io_context& _context;
	EventContainer& _container;
	Session* _session = nullptr;
};