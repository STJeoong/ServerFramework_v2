#include "Handler.h"
#include "Hero.h"
#include <LayerFilter.h>


#pragma region public
Handler::Handler(const WorldConfig& config) : _config(config), _map("data/Main.txt"), _last(std::chrono::system_clock::now())
{
	TJF::addTimerEvt(static_cast<int>(TimerEvent::UPDATE_WORLD));
	LayerFilter::enable(static_cast<int>(Layer::AOI), static_cast<int>(Layer::PLAYER_OBJ));
	LayerFilter::enable(static_cast<int>(Layer::AOI), static_cast<int>(Layer::MONSTER_OBJ));
	LayerFilter::enable(static_cast<int>(Layer::MONSTER_AGGRESSIVE), static_cast<int>(Layer::PLAYER_OBJ));
}
void Handler::handleConnect(int serial)
{
	std::cout << std::format("{} connected\n", serial);
	int id = (1 << 31) | serial;
	std::shared_ptr<Hero> newHero = std::make_shared<Hero>(id, serial);
	_heros.push_back(newHero);
	_map.add(newHero);
}
void Handler::handleDisconnect(int serial)
{
	std::cout << std::format("{} disconnected\n", serial);
	auto it = std::find_if(_heros.begin(), _heros.end(), [serial](const auto& hero) { return hero->serial() == serial; });
	if (it == _heros.end())
		throw std::runtime_error("you try to remove non-existent hero");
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
	case pPacketID::MOVE_REQ: { pMoveReq req = {}; req.ParseFromArray(dataBegin, size); (*it)->hMoveReq(req); break; }
	default: std::cout << "invalid packet id\n"; break;
	}
}
void Handler::handleTimer(int timerEvt)
{
	static boost::asio::steady_timer updateTimer(TJF::poolContext());
	static std::chrono::milliseconds dtUpdate = std::chrono::milliseconds(1000 / _config.fps);

	std::chrono::system_clock::time_point cur = std::chrono::system_clock::now();
	float dt = std::chrono::duration_cast<std::chrono::milliseconds>(cur - _last).count() / 1000.0f;
	_last = cur;
	switch ((TimerEvent)timerEvt)
	{
	case TimerEvent::UPDATE_WORLD: this->setTimer(updateTimer, dtUpdate, timerEvt); _map.update(dt); break;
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