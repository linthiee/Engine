#pragma once
#include <Vector2.h>
#include "Sprite.h"

struct Bullet
{
	Sprite* sprite;

	Vector2 bulletDirection = { 0.0f, 0.0f };

	float bulletSpeed = 0.5f;

	Animation* bulletUp;
	Animation* bulletDown;
	Animation* bulletLeft;
	Animation* bulletRight;
};