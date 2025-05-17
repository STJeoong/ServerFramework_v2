#pragma once
class LayerFilter
{
public:
	static bool detectable(int layerA, int layerB);
	static void enable(int layerA, int layerB);
	static void disable(int layerA, int layerB);
};