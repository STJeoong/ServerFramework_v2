#pragma once
#include <boost/asio.hpp>
#include <vector>
#include <queue>
#include <mutex>
#include "Network.h"

class Session;
class TCPServer : public Network
{
public:
	TCPServer(int netId, boost::asio::io_context& context, const std::string& ip, uint16_t port, int maxSession);
	~TCPServer();
	// I_Network을(를) 통해 상속됨
	virtual void send(int serial, char* data, int size) override;
	virtual void disconnect(int serial) override;
	virtual void handleDisconnect(int serial) override;
private:
	void postAccept(int serial);
	void onAccept(const boost::system::error_code& err, Session* session);

	boost::asio::io_context& _context;
	boost::asio::ip::tcp::acceptor _acceptor;
	std::vector<Session*> _sessions;
	std::queue<int> _q;
	std::mutex _mtx;
};