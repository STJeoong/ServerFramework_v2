#include "pch.h"
#include "Session.h"
#include "TJFInterfaces.h"
#include "TJF.h"

#pragma region public
Session::Session(int serial, INetwork* network, boost::asio::io_context& context)
	: _serial(serial), _network(network), _sock(context) {}
void Session::postRecv()
{
	_sock.async_read_some(boost::asio::buffer(_buf + _rIdx, Session::RECV_BUF_SIZE - _wIdx),
		[this](const boost::system::error_code& err, size_t bytes)
		{
			if (err)
			{
				if (err != boost::asio::error::eof)
					std::cout << std::format("error : {}({})\n", err.message(), err.value());
				else
					std::cout << "연결이 종료되었습니다.\n";

				if (_sock.is_open())
					_sock.close();
				_wIdx = _rIdx = 0;
				while (!_q.empty())
				{
					auto [data, size] = _q.front();
					delete[] data;
					_q.pop();
				}
				_network->handleDisconnect(_serial);
				return;
			}
			_wIdx += bytes;
			PacketHeader* header = reinterpret_cast<PacketHeader*>(_buf + _rIdx);
			while (_wIdx - _rIdx >= sizeof(PacketHeader) && header->size <= _wIdx - _rIdx)
			{
				char* packet = new char[header->size];
				memcpy(packet, _buf + _rIdx, header->size);
				TJFEvent evt = {};
				evt.serial = _serial;
				evt.evtType = TJFEventType::RECV_DATA;
				evt.data = packet;
				TJF::addEvent(evt);
				_rIdx += header->size;
			}
			if (_rIdx > 0)
				memcpy(_buf, _buf + _rIdx, _wIdx - _rIdx);
			_wIdx -= _rIdx;
			_rIdx = 0;
			this->postRecv();
		});
}
void Session::postSend(char* data, int size)
{
	std::lock_guard<std::mutex> lock(_mtx);
	_q.push({ data, size });
	if (_q.size() > 1)
		return;
	boost::asio::async_write(_sock, boost::asio::buffer(data, size), std::bind(&Session::onSend, this, std::placeholders::_1));
}
#pragma endregion

#pragma region private
void Session::onSend(const boost::system::error_code& err)
{
	std::lock_guard<std::mutex> lock(_mtx);
	auto [data, size] = _q.front();
	delete[] data;
	_q.pop();
	if (_q.empty())
		return;
	boost::asio::async_write(_sock, boost::asio::buffer(data, size), std::bind(&Session::onSend, this, std::placeholders::_1));
}
#pragma endregion
