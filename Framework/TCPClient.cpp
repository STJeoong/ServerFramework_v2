#include "pch.h"
#include "TCPClient.h"
#include "Session.h"
#include "TJF.h"

#pragma region public
TCPClient::TCPClient(boost::asio::io_context& context, EventContainer& container, const std::string& ip, uint16_t port)
	: _context(context), _container(container)
{
	_session = new Session(context, container, this, 0);
	boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::make_address(ip), port);
	_session->sock().async_connect(endpoint,
		[this](const boost::system::error_code& err)
		{
			TJFEvent evt = {};
			if (err)
			{
				evt.evtType = TJFEventType::CONNECT_FAIL;
				_container.push(evt);
			}
			else
			{
				evt.evtType = TJFEventType::CONNECT;
				_container.push(evt);
				_session->postRecv();
			}
		});
}
void TCPClient::send(int serial, char* data, int size)
{
	_session->postSend(data, size);
}
void TCPClient::disconnect(int serial)
{
	_session->disconnect();
}
#pragma endregion

#pragma region private
#pragma endregion