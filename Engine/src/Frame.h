#pragma once
#include "Export.h"


struct UVCoords
{
	float u;
	float v;
};

class BASEGAME_API Frame
{
public:
	Frame();
	~Frame();
	UVCoords uvCoords[4];
};
