#include "Map.h"
#include "Object.h"
#include "DynamicMapTree.h"


#pragma region public
void Map::update(int dt)
{
	for (Object* obj : _objs)
		if (obj->active())
			obj->update(dt);
}
#pragma endregion

#pragma region private
#pragma endregion