#pragma once
#include <Object.h>
#include <queue>
#include "protocol.pb.h"

class Hero : public Object
{
	friend class Client;
public:
	Hero(int id, int serial);
	int serial() const { return _serial; }
	void hMoveReq(const pMoveReq& req);
protected:
	virtual void update(float dt) override;
	virtual void onTriggerEnter(AABBCollider* my, AABBCollider* other) override;
	virtual void onTriggerExit(AABBCollider* my, AABBCollider* other) override;

private:
	void broadcast(pPacketID packetID);
	void broadcast(pPacketID packetID, const google::protobuf::Message& message);

	const int _serial = 0;
	bool _arrived = true;
	float _speed = 5.0f;
	AABBCollider* _objCollider = nullptr;
	AABBCollider* _aoiCollider = nullptr;
};