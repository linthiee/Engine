#pragma once
#include "BaseGame.h"
#include "Triangle.h"
#include "Square.h"
#include "Sprite.h"


enum class Directions
{
	Idle,
	Up,
	Down,
	Left,
	Right
};

class Game : public BaseGame
{
public:
	Game();
	~Game();

	void Init() override;
	void Update() override;
	void Deinit() override;

private:

	void InitAnimations();
	void HandlePlayerInput();
	void UpdateEntities();
	void DrawEntities();
	void CheckGameBounds(Sprite* player);
	bool HasCollidedWithGameBounds(Sprite* player);

	Sprite* knuckles;
	Sprite* rock;

	Animation* knucklesIdleAnim;
	Animation* knucklesWalkRightAnim;
	Animation* spinDash;
	Animation* collision;

	Directions pastDirection = Directions::Down;
};