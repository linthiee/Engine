#include "Timer.h"
#include "Game.h"
#include <iostream>
bool isColliding = false;

void Game::Init()
{
	Material* shader = new Material("res/Shaders/BasicShader.vertex", "res/Shaders/BasicShader.fragment");
	Material* texShader = new Material("res/Textures/TextureShader.vertex", "res/Textures/TextureShader.fragment");

	knuckles = new Sprite(render, "res/Textures/knuckles.png", 32.0f);
	rock = new Sprite(render, "res/Textures/rock.png", 64.0f);

	rock->setPos(Vector2(2.0f, 2.0f));
	knuckles->setPos(Vector2(0.0f, 0.0f));

	knuckles->setMaterial(texShader);
	rock->setMaterial(texShader);

	knuckles->setCollider(Vector2(0.6f, 0.6f), Vector2(0.0f, -0.1f));
	rock->setCollider(Vector2(1.3f, 0.8f), Vector2(0.0f, 0.0f));

	InitAnimations();

	rock->SetAnimation(rockIdle);
}

void Game::Update()
{
	HandlePlayerInput();
	UpdateEntities();
	DrawEntities();
}

void Game::Deinit()
{
	delete triangle;
	delete square;

	triangle = nullptr;
	square = nullptr;
}

void Game::InitAnimations()
{
	idle = new Animation();
	idle->AddFrame(0.0f, 0.0f, 34.0f, 39.9f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);

	walk = new Animation();
	walk->AddFrame(0.0f, 44.0f, 30.0f, 37.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(36.0f, 46.0f, 31.0f, 37.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(76.0f, 45.0f, 41.0f, 39.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(125.0f, 44.0f, 37.0f, 38.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(175.0f, 43.0f, 27.0f, 38.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(247.0f, 44.0f, 40.0f, 38.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	walk->AddFrame(293.0f, 47.0f, 36.0f, 36.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);

	spin = new Animation();
	spin->AddFrame(0.0f, 131.0f, 32.0f, 27.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	spin->AddFrame(34.0f, 131.0f, 30.0f, 27.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.5f);
	spin->AddFrame(66.0f, 131.0f, 30.0f, 27.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.3f);
	spin->AddFrames(66.0f, 131.0f, 94.0f / 3.0, 27.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.2f, 3);
	spin->AddFrame(162.0f, 132.0f, 30.0f, 27.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.2f);

	collide = new Animation();
	collide->AddFrame(427.0f, 97.0f, 31.0f, 34.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	collide->AddFrame(466.0f, 96.0f, 26.0f, 35.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f);
	collide->AddFrames(500.0f, 96.0f, 60.0f / 2.0f, 35.0f, knuckles->GetTextureWidth(), knuckles->GetTextureHeight(), 0.6f, 2);

	rockIdle = new Animation();
	rockIdle->AddFrame(78.0f, 20.0f, 81.0f, 57.0f, rock->GetTextureWidth(), rock->GetTextureHeight(), 1000);
}

void Game::HandlePlayerInput()
{
	if (input->isMouseButtonPressed(MOUSE_BUTTON_LEFT))
		std::cout << "X: " << input->getMousePos().x << " Y: " << input->getMousePos().y << "\r\r\r";

	float speed = 0.03f;
	Vector2 direction(0.0f, 0.0f);

	if (input->isKeyPressed(KEY_W))
		direction.y += 1.0f;
	if (input->isKeyPressed(KEY_S))
		direction.y -= 1.0f;
	if (input->isKeyPressed(KEY_D))
	{
		direction.x += 1.0f;
		knuckles->FlipX(false);
	}
	if (input->isKeyPressed(KEY_A))
	{
		direction.x -= 1.0f;
		knuckles->FlipX(true);
	}

	bool isSpinning = input->isKeyPressed(KEY_E);
	bool collided = false;

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		direction = Normalize(direction);
		float moveX = direction.x * speed;
		float moveY = direction.y * speed;

		Vector2 pos = knuckles->getPos();

		float prevX = pos.x;
		pos.x += moveX;
		knuckles->setPos(pos);
		CheckGameBounds(knuckles);
		pos = knuckles->getPos();

		if (collisionManager->CheckAABB(knuckles, rock))
		{
			collided = true;

			Vector2 rockPos = rock->getPos();
			rock->setPos(Vector2(rockPos.x + moveX, rockPos.y));
			CheckGameBounds(rock);

			if (collisionManager->CheckAABB(knuckles, rock))
			{
				pos.x = prevX;
				knuckles->setPos(pos);
			}
		}

		float prevY = pos.y;
		pos.y += moveY;
		knuckles->setPos(pos);
		CheckGameBounds(knuckles);
		pos = knuckles->getPos();

		if (collisionManager->CheckAABB(knuckles, rock))
		{
			collided = true;

			Vector2 rockPos = rock->getPos();
			rock->setPos(Vector2(rockPos.x, rockPos.y + moveY));
			CheckGameBounds(rock);

			if (collisionManager->CheckAABB(knuckles, rock))
			{
				pos.y = prevY;
				knuckles->setPos(pos);
			}
		}
	}

	if (isSpinning)
	{
		knuckles->SetAnimation(spin);
		knuckles->resetColliderToDefault();
	}
	else if (collided)
		knuckles->SetAnimation(collide);
	else if (direction.x != 0.0f || direction.y != 0.0f)
		knuckles->SetAnimation(walk);
	else
		knuckles->SetAnimation(idle);

	if (input->isKeyPressed(KEY_X))
		knuckles->setCollider(Vector2{ 20.0f, 0.0f }, Vector2{ 0.0f, 0.0f });

}

void Game::UpdateEntities()
{
	knuckles->UpdateAnimation(timer);
}

void Game::DrawEntities()
{
	knuckles->Draw();
	rock->Draw();
}

void Game::CheckGameBounds(Sprite* player)
{
	Vector2 topLeft = render->ScreenToWorld(Vector2(0.0f, 0.0f));
	Vector2 bottomRight = render->ScreenToWorld(Vector2(static_cast<float>(render->GetWidth()),static_cast<float>(render->GetHeight())));

	AABB box = player->getAABB();
	Vector2 pos = player->getPos();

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

	player->setPos(pos);
}

Game::Game()
{

}

Game::~Game() {}