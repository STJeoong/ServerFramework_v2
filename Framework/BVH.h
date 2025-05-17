#pragma once
#include <vector>
#include "AABB.h"
#include "BVHNode.h"
#include "TJFUtils.h"

class AABBCollider;
class BVH
{
public:
    BVH();
    ~BVH() { delete _root; }
    BVHNode* insert(AABBCollider* collider);
    void remove(BVHNode* node);
    void move(BVHNode* node);
    void makePairs(const std::vector<BVHNode*>& queryNodes, std::vector<std::pair<BVHNode*, BVHNode*>>& pairs);
private:
    void insertLeaf(BVHNode* leaf);
    void removeLeaf(BVHNode* leaf);
    BVHNode* findBestSibling(BVHNode* leaf);
    void fixUpwards(BVHNode* node);
    BVHNode* balance(BVHNode* a);
    void rr(BVHNode* a);
    void ll(BVHNode* a);
    float cost(BVHNode* node, const AABB& aabb) const;

    ObjectPool<BVHNode> _pool;
    BVHNode* _root = nullptr;
    FastStack<BVHNode*> _stk;
};
