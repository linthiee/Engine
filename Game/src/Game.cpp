#include "Timer.h"
#include "Game.h"
#include "Color.h"
#include <iostream>

void Game::Init()
{
	texture = new TextureImporter("res/Textures/NES - Battle City JPN - General Sprites.png");

	Material* shader = new Material("res/Shaders/MagentaTransparency.vertex", "res/Shaders/MagentaTransparency.fragment");
	texShader = new Material("res/Textures/TextureShader.vertex", "res/Textures/TextureShader.fragment");

	player = new Sprite(render, texture, 16.0f);
	enemy = new Sprite(render, texture, 16.0f);
	tileMap = new TileMap(render, 16.0f);

	tileMap->ImportTileMap("res/Maps/BattleCity.tmx");

	player->setMaterial(texShader);
	enemy->setMaterial(texShader);
	tileMap->setMaterial(texShader);

	player->setCollider(Vector2(0.85f, 0.8f), Vector2(-0.08f, -0.1f));
	enemy->setCollider(Vector2(0.7f, 0.8f), Vector2(-0.05f, -0.1f));

	player->setSpawnPos({ -5.0f, 2.0f });
	enemy->setSpawnPos({ 3.0f, -2.0f });

	InitAnimations();
}

void Game::Update()
{
	HandlePlayerInput();
	UpdateEntities();
	DrawEntities();
}

void Game::Deinit()
{
	delete player;
	delete tileMap;

	delete idle;
	delete up;
	delete down;
	delete left;
	delete right;

	for (int i = 0; i < bullets.size(); i++)
	{
		delete bullets[i]->sprite;
		delete bullets[i];
	}
	bullets.clear();

	player = nullptr;
	tileMap = nullptr;

	idle = nullptr;
	up = nullptr;
	down = nullptr;
	left = nullptr;
	right = nullptr;

	for (int i = 0; i < bullets.size(); i++)
	{
		bullets[i]->sprite = nullptr;
		bullets[i] = nullptr;
	}
	bullets.clear();
}

void Game::SpawnBullet(Material* texShader)
{
	Bullet* bullet = new Bullet();
	bullet->sprite = new Sprite(render, texture, 32.0f);

	bullet->sprite->setMaterial(texShader);
	bullet->sprite->setCollider(Vector2(0.3f, 0.3f), Vector2(-0.05f, -0.1f));

	bullet->bulletDirection = aimDirection;
	bullet->bulletSpeed = 0.08f;

	Vector2 playerPos = player->getPos();
	float spawnOffset = 0.35f;
	Vector2 spawnPos(playerPos.x + bullet->bulletDirection.x * spawnOffset, playerPos.y + bullet->bulletDirection.y * spawnOffset);

	bullet->sprite->setPos(spawnPos);

	InitAnimations(bullet);

	if (bullet->bulletDirection.y > 0.0f)
		bullet->sprite->SetAnimation(bullet->bulletUp);
	else if (bullet->bulletDirection.y < 0.0f)
		bullet->sprite->SetAnimation(bullet->bulletDown);
	else if (bullet->bulletDirection.x > 0.0f)
		bullet->sprite->SetAnimation(bullet->bulletRight);
	else if (bullet->bulletDirection.x < 0.0f)
		bullet->sprite->SetAnimation(bullet->bulletLeft);

	bullets.push_back(bullet);
}

void Game::UpdateBullets()
{
	for (int i = 0; i < bullets.size(); i++)
	{
		Bullet* bullet = bullets[i];
		Vector2 pos = bullet->sprite->getPos();

		pos.x += bullet->bulletDirection.x * bullet->bulletSpeed;
		pos.y += bullet->bulletDirection.y * bullet->bulletSpeed;

		bullet->sprite->setPos(pos);

		bool hitWall = tileMap->CheckCollision(*bullet->sprite);
		bool outOfBounds = HasCollidedWithGameBounds(bullet->sprite);
		bool hitEnemy = !enemyDead && collisionManager->CheckAABB(bullet->sprite, enemy);

		if (hitWall || outOfBounds || hitEnemy)
		{
			if (hitEnemy)
			{
				if (!enemyWasHit)
				{
					enemyHit = true;
					enemyWasHit = true;
				}
				else
					enemyDead = true;
			}

			std::cout << "me fui";

			delete bullet->sprite;
			delete bullet;
			bullets.erase(bullets.begin() + i);
		}
	}
}

void Game::InitAnimations()
{
	float playerTexW = player->GetTextureWidth();
	float playerTexH = player->GetTextureHeight();

	float frameWidth = 16.0f;
	float frameHeight = 15.0f;

	float duration = 0.8f;

	idle = new Animation();
	idle->AddFrame({ 0.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration);

	up = new Animation();
	up->AddFrames({ 0.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration, 2);

	down = new Animation();
	down->AddFrames({ 64.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration, 2);

	left = new Animation();
	left->AddFrames({ 33.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration, 2);

	right = new Animation();
	right->AddFrames({ 96.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration, 2);

	healthy = new Animation();
	healthy->AddFrame({ 128.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, duration);

	dying = new Animation();
	dying->AddFrame({ 128.0f, 0.0f }, { frameWidth, frameHeight }, playerTexW, playerTexH, 0.5);
	dying->AddFrame({ 129.0f, 130.0f }, { 13.0f, 13.0f }, playerTexW, playerTexH, 0.5);

	player->SetAnimation(idle);
	enemy->SetAnimation(healthy);
}

void Game::InitAnimations(Bullet* bullet)
{
	float textureWidth = bullet->sprite->GetTextureWidth();
	float textureHeight = bullet->sprite->GetTextureHeight();

	float duration = 0.8f;

	bullet->bulletUp = new Animation();
	bullet->bulletUp->AddFrame({ 323.0f, 102.0f }, { 3, 4 }, textureWidth, textureHeight, duration);

	bullet->bulletRight = new Animation();
	bullet->bulletRight->AddFrame({ 346.0f, 102.0f }, { 4, 4 }, textureWidth, textureHeight, duration);

	bullet->bulletDown = new Animation();
	bullet->bulletDown->AddFrame({ 339.0f, 102.0f }, { 3, 4 }, textureWidth, textureHeight, duration);

	bullet->bulletLeft = new Animation();
	bullet->bulletLeft->AddFrame({ 330.0f, 102.0f }, { 4, 4 }, textureWidth, textureHeight, duration);

	bullet->sprite->SetAnimation(bullet->bulletUp);
}

void Game::HandlePlayerInput()
{
	bool isCollidingThisFrame = false;

	direction = { 0.0f, 0.0f };
	float speed = 0.03f;

	if (input->isKeyPressed(KEY_W))
	{
		direction.y += 1.0f;

		player->SetAnimation(up);
	}
	if (input->isKeyPressed(KEY_S))
	{
		direction.y -= 1.0f;

		player->SetAnimation(down);
	}

	if (input->isKeyPressed(KEY_D))
	{
		direction.x += 1.0f;

		player->SetAnimation(right);
	}
	if (input->isKeyPressed(KEY_A))
	{
		direction.x -= 1.0f;

		player->SetAnimation(left);
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		direction = Normalize(direction);
		aimDirection = direction;

		Vector2 pos = player->getPos();
		float prevX = pos.x;
		pos.x += direction.x * speed;
		player->setPos(pos);
		if (enemy)
		{
			if (collisionManager->CheckAABB(player, enemy))
			{
				pos.x = prevX;
			}
		}

		float prevY = pos.y;
		pos.y += direction.y * speed;
		player->setPos(pos);
		if (enemy)
		{
			if (collisionManager->CheckAABB(player, enemy))
			{
				pos.y = prevY;
			}
		}

		player->setPos(pos);
		tileMap->CheckCollision(*player);
		CheckGameBounds(player);
	}
	else
	{
		player->SetAnimation(idle);
	}

	bool isShootPressed = input->isMouseButtonPressed(MOUSE_BUTTON_LEFT);
	if (isShootPressed && !wasShootPressed)
	{
		SpawnBullet(texShader);
	}
	wasShootPressed = isShootPressed;

	if (enemy)
	{
		if (enemyHit)
			enemy->SetAnimation(dying);
		if (enemyDead)
		{
			delete enemy;
			enemy = nullptr;
		}
	}
}

void Game::UpdateEntities()
{
	player->UpdateAnimation(timer);

	if (enemy)
		enemy->UpdateAnimation(timer);
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets[i]->sprite->UpdateAnimation(timer);
	}

	UpdateBullets();
}

void Game::DrawEntities()
{
	tileMap->DrawLayer(0);
	tileMap->DrawLayer(1);
	tileMap->DrawLayer(3);

	player->Draw();
	if (enemy)
		enemy->Draw();
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets[i]->sprite->Draw();
	}

	tileMap->DrawLayer(2);

}

void Game::CheckGameBounds(Entity2D* entity)
{
	Vector2 topLeft = render->ScreenToWorld(Vector2(0.0f, 0.0f));
	Vector2 bottomRight = render->ScreenToWorld(Vector2(static_cast<float>(render->GetWidth()), static_cast<float>(render->GetHeight())));

	AABB box = entity->getAABB();
	Vector2 pos = entity->getPos();

	// Izquierda y derecha
	if (box.minX < topLeft.x)
		pos.x += (topLeft.x - box.minX);
	else if (box.maxX > bottomRight.x)
		pos.x -= (box.maxX - bottomRight.x);

	// Abajo y arriba
	if (box.minY < bottomRight.y)
		pos.y += (bottomRight.y - box.minY);
	else if (box.maxY > topLeft.y)
		pos.y -= (box.maxY - topLeft.y);

	entity->setPos(pos);
}

bool Game::HasCollidedWithGameBounds(Sprite* sprite)
{
	Vector2 topLeft = render->ScreenToWorld(Vector2(0.0f, 0.0f));
	Vector2 bottomRight = render->ScreenToWorld(Vector2(static_cast<float>(render->GetWidth()), static_cast<float>(render->GetHeight())));

	AABB box = sprite->getAABB();
	Vector2 pos = sprite->getPos();
	if ((box.minX < topLeft.x) || (box.maxX > bottomRight.x)
		|| (box.minY < bottomRight.y) || (box.maxY > topLeft.y))
		return true;

	return false;
}

Game::Game()
{
	player = nullptr;
	for (int i = 0; i < bullets.size(); i++)
	{
		bullets[i]->sprite = nullptr;
		bullets[i] = nullptr;
	}
	bullets.clear();

	idle = nullptr;
	up = nullptr;
	down = nullptr;
	left = nullptr;
	right = nullptr;
}

Game::~Game() {}