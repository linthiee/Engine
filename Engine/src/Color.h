#pragma once
#include "Export.h"

struct Color
{
	float r;
	float g;
	float b;
	float a;

	Color()
	{
		r = 1.0f;
		g = 1.0f;
		b = 1.0f;
		a = 1.0f;
	}
	Color(float r, float g, float b, float a)
	{
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}
};

namespace Colors
{
	const Color White = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Color Black = { 0.0f, 0.0f, 0.0f, 1.0f };
	const Color Red = { 1.0f, 0.0f, 0.0f, 1.0f };
	const Color Green = { 0.0f, 1.0f, 0.0f, 1.0f };
	const Color Blue = { 0.0f, 0.0f, 1.0f, 1.0f };
	const Color Yellow = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Color Aqua = { 0.0f, 1.0f, 1.0f, 1.0f };
	const Color Magenta = { 1.0f, 0.0f, 1.0f, 1.0f };
};