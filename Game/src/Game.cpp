#include "Timer.h"
#include "Game.h"
#include "Color.h"
#include <iostream>

void Game::Init()
{
	Material* shader = new Material("res/Shaders/MagentaTransparency.vertex", "res/Shaders/MagentaTransparency.fragment");
	Material* texShader = new Material("res/Textures/TextureShader.vertex", "res/Textures/TextureShader.fragment");

	samus = new Sprite(render, "res/Textures/Samus.png", 64.0f);
	chozoStatue = new Sprite(render, "res/Textures/ChozoStatue.png", 64.0f);
	tileMap = new TileMap(render, 16.0f);
	magentaFilter = new Square(render);

	tileMap->importTileMap("res/Maps/SproutsLand.tmx");

	samus->setMaterial(texShader);
	chozoStatue->setMaterial(texShader);

	tileMap->setMaterial(texShader);

	samus->setMaterial(texShader);

	magentaFilter->setColor(Colors::Magenta);
	magentaFilter->setMaterial(shader);
	magentaFilter->setAlpha(0.5f);

	chozoStatue->setPos({ 2.0f, 0.0f });

	samus->setCollider(Vector2(0.4f, 0.7f), Vector2(0.0f, -0.2f));
	chozoStatue->setCollider(Vector2(1.8f, 1.5f), Vector2(0.0f, 0.0f));


	InitAnimations();
}

void Game::Update()
{
	HandlePlayerInput();
	HandleSquareInput();

	UpdateEntities();

	DrawEntities();
}

void Game::Deinit()
{
	delete magentaFilter;
	delete tileMap;

	delete samus;
	delete chozoStatue;

	delete idle;
	delete runningLeft;
	delete runningRight;

	delete chozoStatueNormal;
	delete chozoStatueCollided;

	magentaFilter = nullptr;
	tileMap = nullptr;

	samus = nullptr;
	chozoStatue = nullptr;

	idle = nullptr;
	runningLeft = nullptr;
	runningRight = nullptr;

	chozoStatueNormal = nullptr;
	chozoStatueCollided = nullptr;

}

void Game::InitAnimations()
{
	float samusTexW = samus->GetTextureWidth();
	float samusTexH = samus->GetTextureHeight();

	float chozoTexW = chozoStatue->GetTextureWidth();
	float chozoTexH = chozoStatue->GetTextureHeight();

	float duration = 0.8f;

#pragma region Idle

	idle = new Animation();
	idle->AddFrame({ 24.0f, 6.0f }, { 36.0f, 63.0f }, samusTexW, samusTexH, duration);
	idle->AddFrame({ 91.0f, 6.0f }, { 35.0f, 63.0f }, samusTexW, samusTexH, duration);
	idle->AddFrame({ 155.0f, 6.0f }, { 35.0f, 63.0f }, samusTexW, samusTexH, duration);
	idle->AddFrame({ 219.0f, 6.0f }, { 35.0f, 63.0f }, samusTexW, samusTexH, duration);
	idle->AddFrame({ 284.0f, 6.0f }, { 35.0f, 63.0f }, samusTexW, samusTexH, duration);

#pragma endregion
#pragma region RunningLeft
	runningLeft = new Animation();
	runningLeft->AddFrame({ 23.0f, 178.0f }, { 36.0f, 69.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 97.0f, 177.0f }, { 46.0f, 60.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 178.0f, 176.0f }, { 49.0f, 60.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 260.0f, 176.0f }, { 55.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 260.0f, 176.0f }, { 55.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 344.0f, 177.0f }, { 52.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 433.0f, 178.0f }, { 30.0f, 58.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 508.0f, 177.0f }, { 44.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 585.0f, 176.0f }, { 51.0f, 60.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 668.0f, 177.0f }, { 54.0f, 57.0f }, samusTexW, samusTexH, duration);
	runningLeft->AddFrame({ 751.0f, 178.0f }, { 52.0f, 59.0f }, samusTexW, samusTexH, duration);
#pragma endregion
#pragma region RunningRight

	runningRight = new Animation();
	runningRight->AddFrame({ 24.0f, 254.0f }, { 39.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 104.0f, 254.0f }, { 47.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 181.0f, 253.0f }, { 55.0f, 60.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 258.0f, 253.0f }, { 56.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 340.0f, 253.0f }, { 52.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 436.0f, 254.0f }, { 32.0f, 58.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 511.0f, 254.0f }, { 45.0f, 58.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 589.0f, 253.0f }, { 52.0f, 59.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 667.0f, 253.0f }, { 54.0f, 58.0f }, samusTexW, samusTexH, duration);
	runningRight->AddFrame({ 749.0f, 254.0f }, { 52.0f, 59.0f }, samusTexW, samusTexH, duration);

#pragma endregion

	chozoStatueNormal = new Animation();
	chozoStatueNormal->AddFrame({ 2.0f, 4.0f }, { 114.0f, 108.0f }, chozoTexW, chozoTexH, duration);

	chozoStatueCollided = new Animation();
	chozoStatueCollided->AddFrame({ 123.0f, 4.0f }, { 125.0f, 108.0f }, chozoTexW, chozoTexH, duration);

	samus->SetAnimation(idle);
	chozoStatue->SetAnimation(chozoStatueNormal);
}

void Game::HandlePlayerInput()
{
	bool isCollidingThisFrame = false;

	float speed = 0.03f;
	Vector2 direction(0.0f, 0.0f);

	if (input->isKeyPressed(KEY_W))
	{
		direction.y += 1.0f;
		samus->SetAnimation(runningRight);
	}
	if (input->isKeyPressed(KEY_S))
	{
		direction.y -= 1.0f;
		samus->SetAnimation(runningLeft);
	}

	if (input->isKeyPressed(KEY_D))
	{
		direction.x += 1.0f;
		samus->SetAnimation(runningRight);
	}
	if (input->isKeyPressed(KEY_A))
	{
		direction.x -= 1.0f;
		samus->SetAnimation(runningLeft);
	}

	if (input->isKeyPressed(KEY_B))
	{
		collisionCount = 0;
		wasColliding = false;
		chozoStatue->SetAnimation(chozoStatueNormal);
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		direction = Normalize(direction);
		Vector2 pos = samus->getPos();

		float prevX = pos.x;
		pos.x += direction.x * speed;
		samus->setPos(pos);
		if (collisionManager->CheckAABB(samus, chozoStatue))
		{
			pos.x = prevX;

			isCollidingThisFrame = true;
		}

		float prevY = pos.y;
		pos.y += direction.y * speed;
		samus->setPos(pos);
		if (collisionManager->CheckAABB(samus, chozoStatue))
		{
			pos.y = prevY;

			isCollidingThisFrame = true;
		}

		samus->setPos(pos);
		tileMap->checkCollision(*samus);
		CheckGameBounds(samus);
	}
	else
		samus->SetAnimation(idle);

	if (isCollidingThisFrame && !wasColliding)
	{
		collisionCount++;
		if (collisionCount >= collisionMax)
			chozoStatue->SetAnimation(chozoStatueCollided);
	}

	wasColliding = isCollidingThisFrame;
}

void Game::HandleSquareInput()
{
	float speed = 0.03f;
	Vector2 direction(0.0f, 0.0f);

	if (input->isKeyPressed(KEY_UP))
	{
		direction.y += 1.0f;
	}
	if (input->isKeyPressed(KEY_DOWN))
	{
		direction.y -= 1.0f;
	}
	if (input->isKeyPressed(KEY_LEFT))
	{
		direction.x -= 1.0f;
	}
	if (input->isKeyPressed(KEY_RIGHT))
	{
		direction.x += 1.0f;
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		direction = Normalize(direction);
		Vector2 pos = magentaFilter->getPos();

		pos.x += direction.x * speed;
		pos.y += direction.y * speed;
		magentaFilter->setPos(pos);

		CheckGameBounds(magentaFilter);
	}
}

void Game::UpdateEntities()
{
	samus->UpdateAnimation(timer);
	chozoStatue->UpdateAnimation(timer);
}

void Game::DrawEntities()
{
	tileMap->Draw();

	samus->Draw();
	chozoStatue->Draw();

	magentaFilter->Draw();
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

Game::Game()
{
	collisionCount = 0;
	wasColliding = false;

	magentaFilter = nullptr;
	tileMap = nullptr;

	samus = nullptr;
	chozoStatue = nullptr;

	idle = nullptr;
	runningLeft = nullptr;
	runningRight = nullptr;

	chozoStatueNormal = nullptr;
	chozoStatueCollided = nullptr;
}

Game::~Game() {}