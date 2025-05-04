#include "pch.h"
#include "Session.h"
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
				// 내가 먼저 disconnect하면 등록된 작업이 취소되면서 에러 핸들러 실행
				// 따라서 disconnect()에서는 network->handleDisconnect를 호출할 필요 없음
				// 만약 disconnect에서 network->handleDisconnect를 호출하게 된다면 disconnect 이벤트가 2번 발생함
				if (err != boost::asio::error::eof)
					std::cout << std::format("error : {}({})\n", err.message(), err.value());

				this->disconnect();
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
				evt.evtType = TJFEventType::RECV_DATA;
				evt.serial = _serial;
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
void Session::disconnect()
{
	if (!_sock.is_open())
		return;
	_sock.shutdown(boost::asio::socket_base::shutdown_both);
	_sock.close();
	_rIdx = _wIdx = 0;
}
#pragma endregion

#pragma region private
void Session::onSend(const boost::system::error_code& err)
{
	std::lock_guard<std::mutex> lock(_mtx);
	if (err)
	{
		while (!_q.empty())
		{
			auto [data, size] = _q.front();
			delete[] data;
			_q.pop();
		}
	}
	else
	{
		auto [data, size] = _q.front();
		delete[] data;
		_q.pop();
		if (_q.empty())
			return;
		boost::asio::async_write(_sock, boost::asio::buffer(data, size), std::bind(&Session::onSend, this, std::placeholders::_1));
	}
}
#pragma endregion
