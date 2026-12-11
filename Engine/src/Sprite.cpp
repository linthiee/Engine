#include "Sprite.h"

Sprite::Sprite()
{
	ownsImporter = false;
	importer = nullptr;
	animation = nullptr;
	pixelsPerUnit = 32.0f;
	isFlippedX = false;
}

Sprite::Sprite(Renderer* renderer, const char* texturePath, float pixelsPerUnit) : Entity2D(renderer), pixelsPerUnit(pixelsPerUnit)
{
	ownsImporter = false;
	importer = new TextureImporter(texturePath);
	ownsImporter = true;
	Init();
}

Sprite::Sprite(Renderer* renderer, TextureImporter* sharedTexture, float pixelsPerUnit) : Entity2D(renderer), pixelsPerUnit(pixelsPerUnit)
{
	ownsImporter = false;
	importer = sharedTexture;
	Init();
}

void Sprite::Init()
{
	animation = nullptr;

	if (importer->GetWidth() > 0 && importer->GetHeight() > 0)
	{
		setScale(Vector2(importer->GetWidth() / pixelsPerUnit, importer->GetHeight() / pixelsPerUnit));
	}

	positions =
	{
		// X,     Y,     R,    G,    B,    U,    V
		-0.5f, -0.5f,  1.0f, 1.0f, 1.0f,  0.0f, 0.0f, 
		 0.5f, -0.5f,  1.0f, 1.0f, 1.0f,  1.0f, 0.0f, 
		 0.5f,  0.5f,  1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 
		-0.5f,  0.5f,  1.0f, 1.0f, 1.0f,  0.0f, 1.0f  
	};

	indices =
	{
		0, 1, 2,
		2, 3, 0
	};

	InitBuffer();
}

Sprite::~Sprite()
{
	Destroy();
}

void Sprite::SetAnimation(Animation* animation)
{
	if (this->animation == animation)
		return;

	this->animation = animation;
	if (animation && !animation->GetFrames().empty())
		SetUVs(animation->GetFrames()[0]);
}

void Sprite::UpdateAnimation(Timer* timer)
{
	if (!animation || animation->GetFrames().empty())
		return;

	animation->Update(*timer);

	if (!animation->HasFrameChanged())
		return;

	int currentFrame = animation->CurrentFrame();
	SetUVs(animation->GetFrames()[currentFrame]);
}

void Sprite::SetUVs(Frame& frame)
{
	//abajo izquierda
	positions[5] = frame.uvCoords[0].u;
	positions[6] = frame.uvCoords[0].v;

	//abajo derecha
	positions[12] = frame.uvCoords[1].u;
	positions[13] = frame.uvCoords[1].v;

	//arriba derecha
	positions[19] = frame.uvCoords[3].u;
	positions[20] = frame.uvCoords[3].v;

	//arriba izquierda
	positions[26] = frame.uvCoords[2].u;
	positions[27] = frame.uvCoords[2].v;

	if (frame.width > 0.0f && frame.height > 0.0f)
	{
		float width = frame.width / pixelsPerUnit;
		float height = frame.height / pixelsPerUnit;
		setScale(Vector2(isFlippedX ? -width : width, height));
	}

	renderer->UpdateVBO(vbo, positions.data(), positions.size() * sizeof(float));
}

void Sprite::FlipX(bool flip)
{
	isFlippedX = flip;
	float absX = std::abs(scale.x);
	setScale(Vector2(isFlippedX ? -absX : absX, scale.y));
}

void Sprite::InitBuffer()
{
	renderer->InitBuffers(positions.data(), positions.size() * sizeof(float), indices.data(), indices.size() * sizeof(unsigned int), vao, vbo, ibo, true);
}

void Sprite::Draw()
{
	if (!material || !importer) 
		return;

	importer->Bind(0);
	material->SetUniform1i("u_Texture", 0);

	renderer->BindVAO(vao);
	Entity2D::Draw(indices.size());
}

void Sprite::Destroy()
{
	if (vao != 0 && renderer)
	{
		renderer->DeleteBuffers(vao, vbo, ibo);
		vao = 0;
	}
	if (importer)
	{
		if (ownsImporter)
			delete importer;

		importer = nullptr;
	}
	positions.clear();
	indices.clear();
}