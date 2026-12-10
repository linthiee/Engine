#pragma once
#include "Entity.h"
#include "Color.h"

struct AABB
{
	float minX;
	float maxX;
	float minY;
	float maxY;
};

class BASEGAME_API Entity2D : public Entity
{
protected:
	Color color;
	Material* material;

	Vector2 colliderSize = { 0.0f, 0.0f };
	Vector2 colliderOffset = { 0.0f, 0.0f };

	Vector2 defaultColliderSize = { 0.0f, 0.0f };
	Vector2 defaultColliderOffset = { 0.0f, 0.0f };

	bool hasDefaultCollider;
public:
	Entity2D();
	Entity2D(Renderer* renderer);
	Entity2D(Renderer* renderer, Vector2 pos, Vector3 rot, Vector2 scale);
	virtual ~Entity2D();

	virtual void Draw(int vertexCount);

	void setMaterial(Material* material);
	Material* getMaterial() const;

	void setCollider(Vector2 size, Vector2 offset);
	void resetColliderToDefault();
	AABB getAABB() const;

	void setColor(Color newColor);
	void setAlpha(float alpha);
};

