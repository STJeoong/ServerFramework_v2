#pragma once
#include <stdint.h>
const int MAX_HERO = 3;
enum class TimerEvent
{
	UPDATE_WORLD,
};
enum class Layer
{
	PLAYER_OBJ,
	MONSTER_OBJ,
	AOI,
	MONSTER_AGGRESSIVE
};