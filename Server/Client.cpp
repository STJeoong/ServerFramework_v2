#include "Client.h"
#include "Hero.h"

#pragma region public
Client::Client()
{
	// TODO : db 불러오기
}
Client::~Client()
{
	// TODO : db 저장
}
bool Client::inGame(int idx)
{
	if (_heros[idx].use_count() == 0)
		return false;
	_cur = idx;
	_heros[_cur]->_map->add(_heros[_cur]);
	_state = ClientState::IN_GAME;
	return true;
}
void Client::outGame()
{
	_cur = -1;
	_state = ClientState::LOBBY;
}
void Client::moveMap(Map* newMap)
{
	Hero* hero = _heros[_cur].get();
	if (hero->_map != nullptr)
		hero->_map->remove(_heros[_cur]);
	hero->_map = newMap;
	if (newMap == nullptr)
		return;
	hero->_map->add(_heros[_cur]);
}
#pragma endregion