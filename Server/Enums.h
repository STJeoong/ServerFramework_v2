#pragma once
#include <stdint.h>
const float EPSILON = 0.0001f;
const float SQR_EPSILON = 0.00000001f;
enum class TimerEvent
{
	UPDATE_WORLD,
};
enum class NetworkID
{
	SERVER,
};