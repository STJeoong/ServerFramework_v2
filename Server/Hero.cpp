#include "Hero.h"
#include <TJF.h>
#include "Utils.h"
Hero::Hero(int id, int serial) : Object(id), _serial(serial)
{
	pWelcomeNotify notify = {};
	pObjInfo* info = notify.mutable_info();
	pVec3* pos = info->mutable_pos();
	pVec3* forward = info->mutable_forward();

	info->set_id(_id);
	*pos = Utils::vec3ToPVec3(_position);
	*forward = Utils::vec3ToPVec3(_forward);
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::WELCOME_NOTIFY), notify);
}
void Hero::writeInfo(pObjInfo& info) const
{
	pVec3* pos = info.mutable_pos();
	pVec3* forward = info.mutable_forward();

	info.set_id(_id);
	*pos = Utils::vec3ToPVec3(_position);
	*forward = Utils::vec3ToPVec3(_forward);
} 
void Hero::hMoveReq(const pMoveReq& req)
{
	_position = Utils::pVec3ToVec3(req.cur());
	_forward = Utils::pVec3ToVec3(req.dest()) - Utils::pVec3ToVec3(req.cur());
	pMoveResp resp = {};
	resp.set_rc(pRespCode::OK);
	TJF::sendPacket(_serial, static_cast<int>(pPacketID::MOVE_RESP), resp);
}