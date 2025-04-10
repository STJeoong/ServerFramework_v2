#include "TCPServer.h"
#include "Session.h"
#include <iostream>
#include "TJF.h"

#pragma region public
TCPServer::TCPServer(int netId, boost::asio::io_context& context, const std::string& ip, uint16_t port, int maxSession)
	: Network(netId), _context(context), _acceptor(context, boost::asio::ip::tcp::endpoint(boost::asio::ip::make_address(ip), port))
{
	for (int i = 0; i < maxSession; ++i)
	{
		Session* session = new Session(i, this, context);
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
	TJFEvent evt = {};
	evt.serial = serial;
	evt.evtType = TJFEventType::DISCONNECT;
	TJF::addEvent(this->netId(), evt);
	std::cout << serial << " 클라이언트 접속 종료\n";

	this->postAccept(serial);
}
void TCPServer::send(int serial, char* data, int size)
{
	_sessions[serial]->postSend(data, size);
}
void TCPServer::disconnect(int serial)
{
	if (_sessions[serial]->sock().is_open())
		_sessions[serial]->sock().close();
	this->handleDisconnect(serial);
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
	if (!err)
	{
		std::cout << session->serial() << " 클라이언트 접속 완료\n";
		TJFEvent evt = {};
		evt.serial = session->serial();
		evt.evtType = TJFEventType::CONNECT;
		TJF::addEvent(this->netId(), evt);
		session->postRecv();
	}

	std::lock_guard<std::mutex> lock(_mtx);
	_q.pop();
	if (_q.empty())
		return;
	int serial = _q.front();
	_acceptor.async_accept(_sessions[serial]->sock(),
		std::bind(&TCPServer::onAccept, this, std::placeholders::_1, _sessions[serial]));
}
#pragma endregion