#include "Hero.h"
#include <TJF.h>
#include "Utils.h"
#include "HandlerEnums.h"
#pragma region public
Hero::Hero(int id, int serial) : Object(id), _serial(serial)
{
	pWelcomeNotify notify = {};
	pObjInfo* info = notify.mutable_info();
	AABBDefine objColliderDef = {};
	AABBDefine aoiColliderDef = {};

	Utils::writeInfo(*this, *info);
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::WELCOME_NOTIFY), notify);

	objColliderDef.layer = static_cast<int>(Layer::PLAYER_OBJ);
	objColliderDef.halfSize = { 0.5f,0.5f,0.5f };
	aoiColliderDef.layer = static_cast<int>(Layer::AOI);
	aoiColliderDef.halfSize = { 8.0f,8.0f,8.0f };
	_objCollider = this->addCollider(objColliderDef);
	_aoiCollider = this->addCollider(aoiColliderDef);
}
void Hero::hMoveReq(const pMoveReq& req)
{
	_triIdx = req.triidx();
	_pos = Utils::pVec3ToVec3(req.cur());
	_dest = Utils::pVec3ToVec3(req.dest());
	_forward = (Utils::pVec3ToVec3(req.dest()) - Utils::pVec3ToVec3(req.cur())).normalized();
	_arrived = false;

	// TODO : 이동 확인
	pMoveResp resp = {};
	resp.set_rc(pRespCode::OK);
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::MOVE_RESP), resp);

	pMoveNotify notify = {};
	Utils::writeInfo(*this, *notify.mutable_info());
	this->broadcast(pPacketID::MOVE_NOTIFY, notify);
}
#pragma endregion





#pragma region protected
void Hero::update(float dt)
{
	Object::update(dt);
	if (_arrived)
		return;

	const NavMesh& nav = _map->nav();
	int area = nav.tris()[_triIdx].area();
	float cost = nav.costs()[area];
	float speed = _speed / cost;

	if ((_dest - _pos).squaredLen() < speed * speed * dt * dt)
	{
		_pos = _dest;
		_arrived = true;
	}
	else
		_pos += _forward * speed * dt;
}
void Hero::onTriggerEnter(AABBCollider* my, AABBCollider* other)
{
	Object::onTriggerEnter(my, other);
	if (my != _aoiCollider)
		return;
	pObjEnterNotify notify = {};
	Object& otherObj = other->attachedObj();
	pObjInfo* info = notify.mutable_info();

	Utils::writeInfo(otherObj, *info);
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::OBJ_ENTER_NOTIFY), notify);
}
void Hero::onTriggerExit(AABBCollider* my, AABBCollider* other)
{
	Object::onTriggerExit(my, other);
	if (my != _aoiCollider)
		return;
	pObjExitNotify notify = {};
	notify.set_id(other->attachedObj().id());
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::OBJ_EXIT_NOTIFY), notify);
}
#pragma endregion





#pragma region private
void Hero::broadcast(pPacketID packetID)
{
	for (AABBCollider* collider : _objCollider->overlapped())
	{
		if (collider->layer() != static_cast<int>(Layer::AOI))
			continue;
		Hero& otherHero = static_cast<Hero&>(collider->attachedObj());
		TJF::sendPacket(otherHero._serial, static_cast<int>(packetID));
	}
}
void Hero::broadcast(pPacketID packetID, const google::protobuf::Message& message)
{
	for (AABBCollider* collider : _objCollider->overlapped())
	{
		if (collider->layer() != static_cast<int>(Layer::AOI))
			continue;
		Hero& otherHero = static_cast<Hero&>(collider->attachedObj());
		TJF::sendPacket(otherHero._serial, static_cast<int>(packetID), message);
	}
}
#pragma endregion