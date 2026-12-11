#pragma once
#include "Vector2.h"

struct UVCoords
{
	float u;
	float v;
};

class Frame
{
public:
	Frame();
	Frame(Vector2 pixelPos, Vector2 size, float textureWidth, float textureHeight);

	~Frame();

	UVCoords uvCoords[4];

	float width;
	float height;
};
