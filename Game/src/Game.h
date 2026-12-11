#pragma once
#include "BaseGame.h"
#include "Triangle.h"
#include "Square.h"
#include "Sprite.h"
#include "Tilemap.h"

#include "Bullet.h"

class Game : public BaseGame
{
public:
	Game();
	~Game();

	void Init() override;
	void Update() override;
	void Deinit() override;

private:

	void SpawnBullet(Material* texShader);
	void UpdateBullets();

	void InitAnimations();
	void InitAnimations(Bullet* bullet);
	void HandlePlayerInput();
	void UpdateEntities();
	void DrawEntities();
	void CheckGameBounds(Entity2D* player);

	bool HasCollidedWithGameBounds(Sprite* sprite);

	TextureImporter* texture;
	Material* texShader;

	Sprite* player;
	Sprite* enemy;
	std::vector<Bullet*> bullets;

	Animation* dying;
	Animation* healthy;

	Animation* idle;
	Animation* up;
	Animation* down;
	Animation* left;
	Animation* right;

	TileMap* tileMap;

	Vector2 direction = { 0.0f, 0.0f };
	Vector2 aimDirection = { 0.0f, 1.0f };

	bool wasShootPressed;
	bool enemyHit;
	bool enemyWasHit;
	bool enemyDead;

};