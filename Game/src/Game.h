#pragma once
#include "BaseGame.h"
#include "Triangle.h"
#include "Square.h"
#include "Sprite.h"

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

	Triangle* triangle;
	Square* square;

	Sprite* knuckles;
	Sprite* rock;

	Animation* idle;
	Animation* walk;
	Animation* collide;
	Animation* spin;

	Animation* rockIdle;
};