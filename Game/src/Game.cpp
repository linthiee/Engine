#include "Timer.h"
#include "Game.h"
#include <cmath>
#include <iostream>

int direction = 1;

static void SetRockUVs(Sprite& rock);

void Game::Init()
{
	Material* texShader = new Material("res/Textures/TextureShader.vertex", "res/Textures/TextureShader.fragment");

	knuckles = new Sprite(render, "res/Textures/Knuckles Spritesheet.png");
	rock = new Sprite(render, "res/Textures/Rock.png");

	knuckles->setMaterial(texShader);
	rock->setMaterial(texShader);

	rock->setPos(Vector2(2.0f, 2.0f));

	InitAnimations();
	SetRockUVs(*rock);

	knuckles->setColliderScale(Vector2(0.15f, 0.15f));
	rock->setColliderScale(Vector2(0.65f, 0.65f));
}

void Game::Update()
{
	HandlePlayerInput();
	UpdateEntities();
	DrawEntities();
}

void Game::Deinit()
{
}

void Game::InitAnimations()
{
	float knucklesTexW = knuckles->GetTextureWidth();
	float knucklesTexH = knuckles->GetTextureHeight();

	float usableW = (knucklesTexW * (569.0f / 646.0f)) - 1.0f;
	float usableH = (knucklesTexH * (391.0f / 473.0f)) - 1.0f;

	float knucklesFrameW = 40.75f;
	float knucklesFrameH = usableH / 9.0f;

	float duration = 0.6f;

	knucklesIdleAnim = new Animation();
	knucklesIdleAnim->AddFrame(0.0f, knucklesFrameH * 10.0f, knucklesFrameW, knucklesFrameH, knucklesTexW, knucklesTexH, duration, 1);

	knucklesWalkRightAnim = new Animation();
	knucklesWalkRightAnim->AddFrame(1.0f, (knucklesFrameH * 9.0f), knucklesFrameW, knucklesFrameH, knucklesTexW, knucklesTexH, duration, 9);

	spinDash = new Animation();
	spinDash->AddFrame(0.0f, knucklesFrameH * 7.0f, knucklesFrameW, knucklesFrameH, knucklesTexW, knucklesTexH, duration, 4);

	collision = new Animation();
	collision->AddFrame(knucklesFrameW * 11.0f, knucklesFrameH * 8.0f, knucklesFrameW, knucklesFrameH, knucklesTexW, knucklesTexH, duration, 4);

	knuckles->SetAnimation(knucklesIdleAnim);
}

void Game::HandlePlayerInput()
{
	if (input->isMouseButtonPressed(MOUSE_BUTTON_LEFT))
		std::cout << "X: " << input->getMousePos().x << " Y: " << input->getMousePos().y << "\r\r\r";

	float speed = 0.003f;
	Vector2 direction(0.0f, 0.0f);

	if (input->isKeyPressed(KEY_W))
	{
		pastDirection = Directions::Up;
		direction.y += 1.0f;
		knuckles->SetAnimation(knucklesIdleAnim);
	}
	if (input->isKeyPressed(KEY_S))
	{
		pastDirection = Directions::Down;
		direction.y -= 1.0f;
		knuckles->SetAnimation(knucklesIdleAnim);
	}
	if (input->isKeyPressed(KEY_D))
	{
		knuckles->FlipX(false);

		pastDirection = Directions::Right;
		direction.x += 1.0f;
		knuckles->SetAnimation(knucklesWalkRightAnim);
	}
	if (input->isKeyPressed(KEY_A))
	{
		knuckles->FlipX(true);

		pastDirection = Directions::Left;
		direction.x -= 1.0f;
		knuckles->SetAnimation(knucklesWalkRightAnim);
	}

	if (input->isKeyPressed(KEY_E))
	{
		knuckles->SetAnimation(spinDash);
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		std::cout << direction.x << ", " << direction.y;

		direction = Normalize(direction);

		Vector2 previousKnucklesPos = knuckles->getPos();

		float moveX = direction.x * speed * timer->timeBetweenFrames();
		float moveY = direction.y * speed * timer->timeBetweenFrames();

		knuckles->setPos(Vector2(previousKnucklesPos.x + moveX, previousKnucklesPos.y + moveY));
		CheckGameBounds(knuckles);

		if (collisionManager->CheckAABB(knuckles, rock))
		{
			Vector2 previousRockPos = rock->getPos();

			rock->setPos(Vector2(previousRockPos.x + moveX, previousRockPos.y + moveY));

			CheckGameBounds(rock);

			knuckles->SetAnimation(collision);


			if (collisionManager->CheckAABB(knuckles, rock))
			{
				knuckles->setPos(previousKnucklesPos);
			}
		}
	}
	else
	{
		switch (pastDirection)
		{
		case Directions::Up:
			knuckles->SetAnimation(knucklesIdleAnim);
			break;
		case Directions::Left:
			knuckles->SetAnimation(knucklesIdleAnim);
			break;
		case Directions::Right:
			knuckles->SetAnimation(knucklesIdleAnim);
			break;
		case Directions::Down:
		default:
			knuckles->SetAnimation(knucklesIdleAnim);
			break;
		}
	}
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

bool Game::HasCollidedWithGameBounds(Sprite* player)
{
	float orthoY = 5.0f;
	float orthoX = orthoY * (900.0f / 800.0f);

	float halfWidth = std::abs(player->getScale().x) * 0.15f;
	float halfHeight = std::abs(player->getScale().y) * 0.15f;

	Vector2 pos = player->getPos();

	if (pos.x + halfWidth > orthoX || (pos.x - halfWidth < -orthoX) ||
		(pos.y + halfHeight > orthoY) || (pos.y - halfHeight < -orthoY))
		return true;

	return false;
}

void Game::CheckGameBounds(Sprite* player)
{
	float orthoY = 5.0f;
	float orthoX = orthoY * (900.0f / 800.0f);

	float halfWidth = std::abs(player->getScale().x) * 0.15f;
	float halfHeight = std::abs(player->getScale().y) * 0.15f;

	Vector2 pos = player->getPos();

	//derecha e izquierda
	if (pos.x + halfWidth > orthoX)
		pos.x = orthoX - halfWidth;
	else if (pos.x - halfWidth < -orthoX)
		pos.x = -orthoX + halfWidth;

	//arriba y abajo
	if (pos.y + halfHeight > orthoY)
		pos.y = orthoY - halfHeight;
	else if (pos.y - halfHeight < -orthoY)
		pos.y = -orthoY + halfHeight;

	player->setPos(pos);
}

Game::Game()
{
	rock = nullptr;
	knuckles = nullptr;
}

Game::~Game()
{
	rock->Destroy();
	knuckles->Destroy();
}

void SetRockUVs(Sprite& rock)
{
	float rockTexW = rock.GetTextureWidth();
	float rockTexH = rock.GetTextureHeight();

	float pixelX = 68.0f;
	float pixelY = 17.0f;
	float pixelW = 162.0f - 68.0f;
	float pixelH = 84.0f - 17.0f;

	float u0 = pixelX / rockTexW;
	float u1 = (pixelX + pixelW) / rockTexW;

	float v0 = 1.0f - (pixelY / rockTexH);
	float v1 = 1.0f - ((pixelY + pixelH) / rockTexH);

	Frame frame;

	frame.uvCoords[0].u = u0;
	frame.uvCoords[0].v = v1;

	frame.uvCoords[1].u = u1;
	frame.uvCoords[1].v = v1;

	frame.uvCoords[3].u = u1;
	frame.uvCoords[3].v = v0;

	frame.uvCoords[2].u = u0;
	frame.uvCoords[2].v = v0;

	rock.SetUVs(frame);
}
