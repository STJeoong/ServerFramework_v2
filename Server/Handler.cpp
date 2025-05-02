#include "Handler.h"
#include "Enums.h"
#include "World.h"
#include <TJF.h>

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
	static boost::asio::steady_timer worldUpdateTimer(TJF::poolContext());
	switch ((TimerEvent)timerEvt)
	{
	case TimerEvent::UPDATE_WORLD: worldUpdateTimer.expires_after(World::dt()); worldUpdateTimer.async_wait(World::update); break;
	}
}
#pragma endregion