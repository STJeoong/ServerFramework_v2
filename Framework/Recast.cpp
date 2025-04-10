#include "Recast.h"
#include <fstream>
#include "InputGeom.h"
#include "HeightField.h"

#pragma region public static
void Recast::build(const std::string& fileName, NavMeshConfig config)
{
	InputGeom geom;
	geom.load(fileName);

	
	
	HeightField hf;


}
#pragma endregion