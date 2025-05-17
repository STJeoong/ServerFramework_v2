#include "pch.h"
#include "LayerFilter.h"

static bool s_table[64][64] = {};

bool LayerFilter::detectable(int layerA, int layerB)
{
	return s_table[layerA][layerB];
}
void LayerFilter::enable(int layerA, int layerB)
{
	s_table[layerA][layerB] = s_table[layerB][layerA] = true;
}
void LayerFilter::disable(int layerA, int layerB)
{
	s_table[layerA][layerB] = s_table[layerB][layerA] = false;
}