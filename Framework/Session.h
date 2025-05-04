#pragma once
#include <boost/asio.hpp>
#include <iostream>
#include <mutex>
#include <queue>

class INetwork;
class Session
{
	static const int RECV_BUF_SIZE = 1024;
public:
	Session(int serial, INetwork* network, boost::asio::io_context& context);
	boost::asio::ip::tcp::socket& sock() { return _sock; }
	int serial() const { return _serial; }
	void postRecv();
	void postSend(char* data, int size);
	void disconnect();
private:
	void onSend(const boost::system::error_code& err);

	int _serial = -1;
	INetwork* _network = nullptr;
	boost::asio::ip::tcp::socket _sock;

	size_t _rIdx = 0;
	size_t _wIdx = 0;
	char _buf[Session::RECV_BUF_SIZE] = {};

	std::queue<std::pair<char*, int>> _q;
	std::mutex _mtx;
};