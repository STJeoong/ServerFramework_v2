#include "TCPClient.h"
#include "Session.h"
#include <iostream>
#include "TJF.h"

#pragma region public
TCPClient::TCPClient(int netId, boost::asio::io_context& context, const std::string& ip, uint16_t port)
	: Network(netId), _context(context)
{
	_session = new Session(0, this, context);
	boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address(ip), port);
	_session->sock().async_connect(endpoint,
		[this](const boost::system::error_code& err)
		{
			if (err)
				std::cout << "connect failed : " << err.message() << '\n';
			else
			{
				std::cout << "connected\n";
				TJFEvent evt = {};
				evt.evtType = TJFEventType::CONNECT;
				TJF::addEvent(this->netId(), evt);
				_session->postRecv();
			}
		});
}
void TCPClient::handleDisconnect(int serial)
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::DISCONNECT;
	TJF::addEvent(this->netId(), evt);
}
void TCPClient::send(int serial, char* data, int size)
{
	_session->postSend(data, size);
}
void TCPClient::disconnect(int serial)
{
	if (_session->sock().is_open())
		_session->sock().close();
	this->handleDisconnect(serial);
}
#pragma endregion

#pragma region private
#pragma endregion