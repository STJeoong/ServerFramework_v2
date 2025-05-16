#pragma once
#include <memory>
#include <Map.h>
#include "HandlerEnums.h"

enum class ClientState
{
	LOBBY,
	IN_GAME
};
class Hero;
class Client
{
public:
	Client();
	~Client();
	ClientState state() const { return _state; }
	bool inGame(int idx);
	void outGame();
	void moveMap(Map* newMap);
private:
	int _cur = -1;
	std::shared_ptr<Hero> _heros[MAX_HERO];
	ClientState _state = ClientState::LOBBY;
};