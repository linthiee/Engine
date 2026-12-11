#include "Frame.h"

Frame::Frame()
{
	width = 0.0f;
	height = 0.0f;
}

Frame::Frame(Vector2 pixelPos, Vector2 size, float textureWidth, float textureHeight)
{
	width = size.x;
	height = size.y;

	float u0 = pixelPos.x / textureWidth;
	float u1 = (pixelPos.x + size.x) / textureWidth;

	float v0 = 1.0f - (pixelPos.y / textureHeight);
	float v1 = 1.0f - ((pixelPos.y + size.y) / textureHeight);

	uvCoords[0] = { u0, v1 }; // abajo izquierda
	uvCoords[1] = { u1, v1 }; // abajo derecha
	uvCoords[2] = { u0, v0 }; // arriba izquierda
	uvCoords[3] = { u1, v0 }; // arriba derecha
}

Frame::~Frame()
{
}
