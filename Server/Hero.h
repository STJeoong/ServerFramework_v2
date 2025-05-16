#pragma once
#include <Object.h>
#include <queue>
#include "protocol.pb.h"

class Hero : public Object
{
	friend class Client;
public:
	Hero(int id, int serial);
	void writeInfo(pObjInfo& info) const;
	int serial() const { return _serial; }
	void hMoveReq(const pMoveReq& req);
private:
	const int _serial = 0;
};