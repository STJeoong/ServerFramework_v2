#pragma once
#include "AABB.h"
class AABBCollider;
class BVHNode
{
    friend class BVH;
public:
    ~BVHNode() { delete _left; delete _right; }
    bool isLeaf() const { return _left == nullptr; }
    AABBCollider* collider() const { return _collider; }
private:
    AABB _aabb; // 노드가 나타내는 AABB정보. 노드가 관리하는 공간의 경계를 뜻함.
    BVHNode* _parent = nullptr;
    BVHNode* _left = nullptr;
    BVHNode* _right = nullptr;
    int _height = 0; // 현재 노드의 높이 정보. 높이는 depth의 반대라고 보면 됨.
    AABBCollider* _collider = nullptr;
    bool _moved = false;
};