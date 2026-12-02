#include "Timer.h"
#include "Game.h"
#include <iostream>

void Game::Init()
{
	Material* shader = new Material("res/Shaders/BasicShader.vertex", "res/Shaders/BasicShader.fragment");
	Material* texShader = new Material("res/Textures/TextureShader.vertex", "res/Textures/TextureShader.fragment");

	cow = new Sprite(render, "res/Textures/Cow Spritesheet.png", 32.0f);
	bunny = new Sprite(render, "res/Textures/Bunny Spritesheet.png", 32.0f);

	cow->setMaterial(texShader);
	bunny->setMaterial(texShader);

	triangle = new Triangle(render);
	square = new Square(render);

	triangle->setMaterial(shader);
	square->setMaterial(shader);

	cow->setPos(Vector2(2.0f, 2.0f));

	bunny->setCollider(Vector2(0.6f, 0.6f), Vector2(0.0f, -0.1f));
	cow->setCollider(Vector2(0.5f, 0.2f), Vector2(0.0f, -0.2f));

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
	delete triangle;
	delete square;
	delete cow;
	delete bunny;

	delete cowIdleAnim;

	delete idleAnim;
	delete walkDownAnim;
	delete walkUpAnim;
	delete walkLeftAnim;
	delete walkRightAnim;

	triangle = nullptr;
	square = nullptr;
	cow = nullptr;
	bunny = nullptr;

	cowIdleAnim = nullptr;

	idleAnim = nullptr;
	walkDownAnim = nullptr;
	walkUpAnim = nullptr;
	walkLeftAnim = nullptr;
	walkRightAnim = nullptr;
}

void Game::InitAnimations()
{
	float cowTexW = cow->GetTextureWidth();
	float cowTexH = cow->GetTextureHeight();

	float cowFrameW = cowTexW / 3.0f;
	float cowFrameH = cowTexH / 2.0f;

	float texW = bunny->GetTextureWidth();
	float texH = bunny->GetTextureHeight();

	float frameW = texW / 4.0f;
	float frameH = texH / 4.0f;
	float duration = 0.8f;

	cowIdleAnim = new Animation();
	cowIdleAnim->AddFrames({ 0.0f, 0.0f }, { cowFrameW, cowFrameH }, cowTexW, cowTexH, duration, 2);

	idleAnim = new Animation();
	idleAnim->AddFrames({ 0.0f, 0.0f }, { frameW, frameH }, texW, texH, duration, 2);

	walkDownAnim = new Animation();
	walkDownAnim->AddFrames({ frameW * 2.0f, 0.0f }, { frameW, frameH }, texW, texH, duration, 2);

	walkUpAnim = new Animation();
	walkUpAnim->AddFrames({ frameW * 2.0f, frameH * 1.0f }, { frameW, frameH }, texW, texH, duration, 2);

	walkLeftAnim = new Animation();
	walkLeftAnim->AddFrames({ frameW * 2.0f, frameH * 2.0f }, { frameW, frameH }, texW, texH, duration, 2);

	walkRightAnim = new Animation();
	walkRightAnim->AddFrames({ frameW * 2.0f, frameH * 3.0f }, { frameW, frameH }, texW, texH, duration, 2);

	bunny->SetAnimation(walkDownAnim);
	cow->SetAnimation(cowIdleAnim);
}

void Game::HandlePlayerInput()
{
	if (input->isMouseButtonPressed(MOUSE_BUTTON_LEFT))
		std::cout << "X: " << input->getMousePos().x << " Y: " << input->getMousePos().y << "\r\r\r";

	Vector2 translation = triangle->getPos();
	translation.y += 0.01f;
	triangle->setPos(translation);

	float speed = 0.03f;
	Vector2 direction(0.0f, 0.0f);

	if (input->isKeyPressed(KEY_W))
	{
		direction.y += 1.0f;
		bunny->SetAnimation(walkUpAnim);
	}
	if (input->isKeyPressed(KEY_S))
	{
		direction.y -= 1.0f;
		bunny->SetAnimation(walkDownAnim);
	}
	if (input->isKeyPressed(KEY_D))
	{
		direction.x += 1.0f;
		bunny->SetAnimation(walkRightAnim);
	}
	if (input->isKeyPressed(KEY_A))
	{
		direction.x -= 1.0f;
		bunny->SetAnimation(walkLeftAnim);
	}

	if (direction.x != 0.0f || direction.y != 0.0f)
	{
		direction = Normalize(direction);
		Vector2 pos = bunny->getPos();

		float prevX = pos.x;
		pos.x += direction.x * speed;
		bunny->setPos(pos);
		if (collisionManager->CheckAABB(bunny, cow))
		{
			pos.x = prevX;
			bunny->setPos(pos);
		}

		float prevY = pos.y;
		pos.y += direction.y * speed;
		bunny->setPos(pos);
		if (collisionManager->CheckAABB(bunny, cow))
		{
			pos.y = prevY;
			bunny->setPos(pos);
		}

		CheckGameBounds(bunny);
	}
	else
		bunny->SetAnimation(idleAnim);
}

void Game::UpdateEntities()
{
	Vector3 rotation = square->getRot();
	rotation.z += 0.1f;
	square->setRot(rotation);

	bunny->UpdateAnimation(timer);
	cow->UpdateAnimation(timer);
}

void Game::DrawEntities()
{
	triangle->Draw();
	square->Draw();
	cow->Draw();
	bunny->Draw();
}

void Game::CheckGameBounds(Sprite* player)
{
	Vector2 topLeft = render->ScreenToWorld(Vector2(0.0f, 0.0f));
	Vector2 bottomRight = render->ScreenToWorld(Vector2(static_cast<float>(render->GetWidth()), static_cast<float>(render->GetHeight())));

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
	triangle = nullptr;
	square = nullptr;
	cow = nullptr;
	bunny = nullptr;
}

Game::~Game() {}