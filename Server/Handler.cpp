#include "Handler.h"
#include "Enums.h"
#include "World.h"
#include "TJF.h"

#pragma region public
void Handler::handleConnect(int serial)
{
}
void Handler::handleDisconnect(int serial)
{
}
void Handler::handlePacket(int serial, char* data)
{
	PacketHeader* header = reinterpret_cast<PacketHeader*>(data);
	switch (header->id)
	{
	}
}
void Handler::handleTimer(int timerEvt)
{
	switch ((TimerEvent)timerEvt)
	{
	case TimerEvent::UPDATE_WORLD: World::update(); break;
	}
}
#pragma endregion