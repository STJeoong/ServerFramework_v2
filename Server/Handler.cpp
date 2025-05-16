#include "Handler.h"
#include "Hero.h"


#pragma region public
Handler::Handler(const WorldConfig& config) : _config(config), _map("data/Main.txt")
{
	TJF::addTimerEvt(static_cast<int>(TimerEvent::UPDATE_WORLD));
}
void Handler::handleConnect(int serial)
{
	std::cout << std::format("{} connected\n", serial);
	int id = (1 << 31) | serial;
	std::shared_ptr<Hero> newHero = std::make_shared<Hero>(id, serial);
	pObjEnterNotify notify1 = {};
	pObjEnterNotify notify2 = {};
	newHero->writeInfo(*notify1.mutable_info());
	for (auto& hero : _heros)
	{
		TJF::sendPacket(hero->serial(), static_cast<int>(pPacketID::OBJ_ENTER_NOTIFY), notify1);
		hero->writeInfo(*notify2.mutable_info());
		TJF::sendPacket(serial, static_cast<int>(pPacketID::OBJ_ENTER_NOTIFY), notify2);
	}
	_heros.push_back(newHero);
	_map.add(newHero);
}
void Handler::handleDisconnect(int serial)
{
	std::cout << std::format("{} disconnected\n", serial);
	auto it = std::find_if(_heros.begin(), _heros.end(), [serial](const auto& hero) { return hero->serial() == serial; });
	if (it == _heros.end())
		throw std::runtime_error("you try to remove non-existent hero");
	pObjExitNotify notify = {};
	notify.set_id((*it)->id());
	for (auto& hero : _heros)
		if (hero != (*it))
			TJF::sendPacket(hero->serial(), static_cast<int>(pPacketID::OBJ_EXIT_NOTIFY), notify);
	_map.remove(*it);
	_heros.erase(it);
}
void Handler::handlePacket(int serial, char* data)
{
	auto it = std::find_if(_heros.begin(), _heros.end(), [serial](const auto& hero) { return hero->serial() == serial; });
	if (it == _heros.end())
		throw std::runtime_error("you try to access to non-existent hero");

	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);
	char* dataBegin = data + sizeof(PacketHeader);
	int size = header->size - sizeof(PacketHeader);
	
	switch ((pPacketID)header->id)
	{
	case pPacketID::MOVE_REQ:
	{
	pMoveReq req = {};
	req.ParseFromArray(dataBegin, size);
	(*it)->hMoveReq(req);
	pMoveNotify notify = {};
	notify.set_id((*it)->id());
	notify.set_triidx(req.triidx());
	*notify.mutable_cur() = req.cur();
	*notify.mutable_dest() = req.dest();
	for (auto& hero : _heros)
		if (hero != (*it))
			TJF::sendPacket(hero->serial(), static_cast<int>(pPacketID::MOVE_NOTIFY), notify);
	break;
	}
	default: std::cout << "invalid packet id\n"; break;
	}
}
void Handler::handleTimer(int timerEvt)
{
	static boost::asio::steady_timer updateTimer(TJF::poolContext());
	static std::chrono::milliseconds dtUpdate = std::chrono::milliseconds(1000 / _config.fps);

	switch ((TimerEvent)timerEvt)
	{
	case TimerEvent::UPDATE_WORLD: this->setTimer(updateTimer, dtUpdate, timerEvt); _map.update(1.0f / _config.fps); break;
	}
}
void Handler::handleTerminate()
{
	std::cout << "terminated\n";
}
#pragma endregion



#pragma region private
void Handler::setTimer(boost::asio::steady_timer& timer, const std::chrono::milliseconds& ms, int timerEvt)
{
	timer.expires_after(ms);
	timer.async_wait([timerEvt](const auto& err) { if (err) return; TJF::addTimerEvt(timerEvt); });
}
#pragma endregion