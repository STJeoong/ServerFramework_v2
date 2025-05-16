#include "pch.h"
#include "TCPServer.h"
#include "Session.h"
#include "TJF.h"

#pragma region public
TCPServer::TCPServer(boost::asio::io_context& context, EventContainer& container, const std::string& ip, uint16_t port, int maxSession)
	: _context(context), _container(container), _acceptor(context, boost::asio::ip::tcp::endpoint(boost::asio::ip::make_address(ip), port))
{
	for (int i = 0; i < maxSession; ++i)
	{
		Session* session = new Session(context, container, this, i);
		_sessions.push_back(session);
		if (i == 0)
			this->postAccept(i);
		else
			_q.push(i);
	}
}
TCPServer::~TCPServer()
{
	for (int i = 0; i < _sessions.size(); ++i)
		delete _sessions[i];
}
void TCPServer::handleDisconnect(int serial)
{
	_sessions[serial]->disconnect();
	this->postAccept(serial);
}
void TCPServer::send(int serial, char* data, int size)
{
	_sessions[serial]->postSend(data, size);
}
void TCPServer::disconnect(int serial)
{
	_sessions[serial]->disconnect();
}
#pragma endregion

#pragma region private
void TCPServer::postAccept(int serial)
{
	std::lock_guard<std::mutex> lock(_mtx);
	_q.push(serial);
	if (_q.size() > 1)
		return;
	_acceptor.async_accept(_sessions[serial]->sock(),
		std::bind(&TCPServer::onAccept, this, std::placeholders::_1, _sessions[serial]));
}
void TCPServer::onAccept(const boost::system::error_code& err, Session* session)
{
	if (err)
	{
		_acceptor.async_accept(session->sock(),
			std::bind(&TCPServer::onAccept, this, std::placeholders::_1, session));
		return;
	}
	TJFEvent evt = {};
	evt.evtType = TJFEventType::CONNECT;
	evt.serial = session->serial();
	_container.push(evt);
	session->postRecv();

	int serial = 0;
	{
		std::lock_guard<std::mutex> lock(_mtx);
		_q.pop();
		if (_q.empty())
			return;
		serial = _q.front();
	}
	_acceptor.async_accept(_sessions[serial]->sock(),
		std::bind(&TCPServer::onAccept, this, std::placeholders::_1, _sessions[serial]));
}
#pragma endregion