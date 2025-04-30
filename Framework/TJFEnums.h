#pragma once
const float EPSILON = 0.0001f;
const float SQR_EPSILON = 0.00000001f;
enum class TJFEventType
{
	CONNECT,
	DISCONNECT,
	RECV_DATA,
	TIMER,
	TERMINATED
};