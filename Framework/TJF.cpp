#include "TJF.h"
#include <thread>
#include <vector>
#include "EventContainer.h"
#include "Network.h"
#include "I_EventHandler.h"
#include "TCPServer.h"
#include "TCPClient.h"
#include <boost/asio.hpp>

static boost::asio::io_context s_networkcontext;
static boost::asio::io_context s_poolContext;
static EventContainer s_container;
static std::vector<Network*> s_networks;
static std::vector<std::thread> s_networkThreads;
static std::vector<std::thread> s_threadPool;
static std::vector<I_EventHandler*> s_handlers;
static bool s_isRunning = true;

bool TJF::addNetwork(int netId, const NetworkConfig& config, I_EventHandler* handler)
{
	if (s_networks.size() <= netId)
	{
		s_networks.resize((size_t)netId + 1, nullptr);
		s_handlers.resize((size_t)netId + 1, nullptr);
	}

	if (config.network == "server")
		s_networks[netId] = new TCPServer(netId, s_networkcontext, config.ip, config.port, config.maxSession);
	else if (config.network == "client")
		s_networks[netId] = new TCPClient(netId, s_networkcontext, config.ip, config.port);
	else
		return false;

	s_handlers[netId] = handler;
	return true;
}
void TJF::addEvent(int netId, TJFEvent evt)
{
	s_container.push({ netId, evt });
}
void TJF::addTimerEvent(int ms, int timerEvt)
{
	TJF::postJobTimer(ms, [timerEvt](const boost::system::error_code& err)
		{
			if (err) return;
			TJFEvent evt = {};
			evt.evtType = TJFEventType::TIMER;
			evt.timerEvt = timerEvt;
			TJF::addEvent(0, evt);
		});
}
void TJF::postJob(std::function<void()> job)
{
	s_poolContext.post(std::move(job));
}
void TJF::postJobTimer(int ms, std::function<void(const boost::system::error_code&)> job)
{
	static boost::asio::steady_timer s_timer(s_poolContext);

	s_timer.expires_from_now(std::chrono::milliseconds(ms));
	s_timer.async_wait(std::move(job));
}
void TJF::sendPacket(int netId, int serial, char* data, int size)
{
	s_networks[netId]->send(serial, data, size);
}
void TJF::disconnect(int netId, int serial)
{
	s_networks[netId]->disconnect(serial);
}
void TJF::run(int threadCnt, int threadPoolCnt)
{
	boost::asio::make_work_guard(s_poolContext);
	for (int i = 0; i < threadCnt; ++i)
		s_networkThreads.push_back(std::thread([]() { s_networkcontext.run(); }));
	for (int i = 0; i < threadPoolCnt; ++i)
		s_threadPool.push_back(std::thread([]() { s_poolContext.run(); }));
	while (s_isRunning)
	{
		auto [netId, evt] = s_container.pop();
		switch (evt.evtType)
		{
		case TJFEventType::CONNECT: s_handlers[netId]->handleConnect(evt.serial); break;
		case TJFEventType::DISCONNECT: s_handlers[netId]->handleDisconnect(evt.serial); break;
		case TJFEventType::RECV_DATA: s_handlers[netId]->handlePacket(evt.serial, evt.data); delete[] evt.data; break;
		case TJFEventType::TIMER: s_handlers[netId]->handleTimer(evt.timerEvt); break;
		case TJFEventType::TERMINATED: s_isRunning = false; break;
		}
	}
	s_networkcontext.stop();
	s_poolContext.stop();
	for (int i = 0; i < threadCnt; ++i)
		s_networkThreads[i].join();
	for (int i = 0; i < threadPoolCnt; ++i)
		s_threadPool[i].join();
	for (int i = 0; i < s_networks.size(); ++i)
		delete s_networks[i];
	for (int i = 0; i < s_handlers.size(); ++i)
		delete s_handlers[i];
}
void TJF::terminate()
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::TERMINATED;
	TJF::addEvent(0, evt);
}
