#include "pch.h"
#include "TJFCoroutine.h"
#include "TJF.h"

static boost::asio::io_context s_networkContext;
static boost::asio::io_context s_poolContext;
static std::vector<std::thread> s_networkThreads;
static std::vector<std::thread> s_threadPool;
static EventContainer s_container;
static INetwork* s_network = nullptr;
static IEventHandler* s_handler = nullptr;
static NetworkConfig s_netConfig = {};
static bool s_isRunning = true;

boost::asio::io_context& TJF::poolContext()
{
	return s_poolContext;
}
void TJF::setNetwork(const NetworkConfig& config, IEventHandler* handler)
{
	if (config.network == "server")
		s_network = new TCPServer(s_networkContext, s_container, config.ip, config.port, config.maxSession);
	else if (config.network == "client")
		s_network = new TCPClient(s_networkContext, s_container, config.ip, config.port);
	else
		throw std::runtime_error("undefined network type");
	
	if (handler == nullptr)
		throw std::runtime_error("handler is nullptr");
	s_netConfig = config;
	s_handler = handler;
}
const NetworkConfig& TJF::netConfig()
{
	return s_netConfig;
}
void TJF::sendPacket(int serial, int packetID, const google::protobuf::Message& message)
{
	size_t size = message.ByteSizeLong() + sizeof(PacketHeader);
	char* data = new char[size];
	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);

	header->id = packetID;
	header->size = static_cast<uint16_t>(size);
	message.SerializeToArray(data + sizeof(PacketHeader), static_cast<int>(size));
	s_network->send(serial, data, static_cast<int>(size));
}
void TJF::sendPacket(int serial, int packetID)
{
	size_t size = sizeof(PacketHeader);
	char* data = new char[size];
	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);

	header->id = static_cast<uint16_t>(packetID);
	header->size = static_cast<uint16_t>(size);
	s_network->send(serial, data, static_cast<int>(size));
}
void TJF::async(std::function<void()> job)
{
	boost::asio::post(s_poolContext, std::move(job));
}
void TJF::disconnect(int serial)
{
	s_network->disconnect(serial);
}
void TJF::addCoroutine(std::coroutine_handle<CoPolicy> h, std::weak_ptr<ITaskProcessible> processor)
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::COROUTINE;
	evt.handle = h;
	evt.processor = processor;
	s_container.push(evt);
}
void TJF::addTimerEvt(int timerEvt)
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::TIMER;
	evt.timerEvt = timerEvt;
	s_container.push(evt);
}
void TJF::run(int netThreadCnt, int threadPoolCnt)
{
	if (s_network == nullptr || s_handler == nullptr)
		throw std::runtime_error("network or handler is nullptr");

	auto poolGuard = boost::asio::make_work_guard(s_poolContext);
	for (int i = 0; i < netThreadCnt; ++i)
		s_networkThreads.push_back(std::thread([]() { s_networkContext.run(); }));
	for (int i = 0; i < threadPoolCnt; ++i)
		s_threadPool.push_back(std::thread([]() { s_poolContext.run(); }));
	while (s_isRunning)
	{
		TJFEvent evt = s_container.pop();
		switch (evt.evtType)
		{
		case TJFEventType::CONNECT: s_handler->handleConnect(evt.serial); break;
		case TJFEventType::CONNECT_FAIL: s_handler->handleConnectFail(); break;
		case TJFEventType::DISCONNECT: s_handler->handleDisconnect(evt.serial); break;
		case TJFEventType::RECV_DATA: s_handler->handlePacket(evt.serial, evt.data); delete[] evt.data; break;
		case TJFEventType::TIMER: s_handler->handleTimer(evt.timerEvt); break;
		case TJFEventType::TERMINATED: s_handler->handleTerminate(); s_isRunning = false; break;
		case TJFEventType::COROUTINE: { auto s = evt.processor.lock(); if (s == nullptr) evt.handle.destroy(); else s->push(evt.handle); break; }
		}
	}
	s_networkContext.stop();
	poolGuard.reset();
	for (int i = 0; i < netThreadCnt; ++i)
		s_networkThreads[i].join();
	for (int i = 0; i < threadPoolCnt; ++i)
		s_threadPool[i].join();
	delete s_network;
	delete s_handler;
}
void TJF::terminate()
{
	TJFEvent evt = {};
	evt.evtType = TJFEventType::TERMINATED;
	s_container.push(evt);
}