#pragma once
#include <string>
#include <memory>
#include <vector>
#include <queue>
#include "NavMesh.h"
#include "TJFCollision.h"
#include "TJFUtils.h"

class Object;
class Map
{
public:
	Map(const std::string& fileName);
	~Map();
	void add(const std::shared_ptr<Object>& obj);
	void add(AABBCollider* collider);
	void remove(const std::shared_ptr<Object>& obj);
	void remove(AABBCollider* collider);
	void move(AABBCollider* collider);
	void update(float dt);
	const NavMesh& nav() const { return _nav; }
private:
	void pruneOldPairs();
	void importNewPairs();

	std::vector<std::shared_ptr<Object>> _objs;
	std::vector<BVHNode*> _queryNodes;
	std::vector<std::pair<BVHNode*, BVHNode*>> _oldPairs;
	FastVector<std::pair<BVHNode*, BVHNode*>> _newPairs;
	NavMesh _nav;
	BVH _bvh;

	bool _isObjRemoved = false;
	bool _isOldPairRemoved = false;
};

// object, collider 삭제하는 거 예약안받고 바로 삭제해도 될거 같은데?
// exit 이벤트는 사이클 안생기는거 같은데