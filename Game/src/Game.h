#pragma once
#include "BaseGame.h"
#include "Triangle.h"
#include "Square.h"
#include "Sprite.h"
#include "Tilemap.h"

class Game : public BaseGame
{
public:
	Game();
	~Game();

	void Init() override;
	void Update() override;
	void Deinit() override;

private:

	int collisionCount;
	bool wasColliding;
	const int collisionMax = 3;

	void InitAnimations();
	void HandlePlayerInput();
	void HandleSquareInput();
	void UpdateEntities();
	void DrawEntities();
	void CheckGameBounds(Entity2D* player);

	Sprite* samus;
	Sprite* chozoStatue;

	Animation* idle;
	Animation* runningLeft;
	Animation* runningRight;

	Animation* chozoStatueNormal;
	Animation* chozoStatueCollided;

	Square* magentaFilter;
	TileMap* tileMap;
};