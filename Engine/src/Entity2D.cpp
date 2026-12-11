#include "Entity2D.h"

Entity2D::Entity2D()
{
	material = nullptr;
	hasDefaultCollider = false;
}

Entity2D::Entity2D(Renderer* renderer) : Entity(renderer)
{
	this->renderer = renderer;
	material = nullptr;
	hasDefaultCollider = false;
}

Entity2D::Entity2D(Renderer* renderer, Vector2 pos, Vector3 rot, Vector2 scale) : Entity(renderer, pos, rot, scale)
{
	material = nullptr;
	hasDefaultCollider = false;
}

Entity2D::~Entity2D()
{
}

void Entity2D::Draw(int vertexCount)
{
	if (!material)
		return;

	glm::mat4 mvp = renderer->getProjectionMat4x4() * renderer->getViewMat4x4() * getTRSMatrix();
	material->SetUniformMat4f("u_MVP", mvp);
	renderer->SetVertexColor(color.r, color.g, color.b, color.a);

	renderer->Draw(vertexCount);
}

void Entity2D::setMaterial(Material* material)
{
	this->material = material;
}

Material* Entity2D::getMaterial() const
{
	return material;
}

void Entity2D::setCollider(Vector2 size, Vector2 offset)
{
	colliderSize = size;
	colliderOffset = offset;

	if (!hasDefaultCollider)
	{
		defaultColliderSize = size;
		defaultColliderOffset = offset;
		hasDefaultCollider = true;
	}
}

void Entity2D::resetColliderToDefault()
{
	colliderSize = defaultColliderSize;
	colliderOffset = defaultColliderOffset;
}


AABB Entity2D::getAABB() const
{
	float halfWidth = (colliderSize.x > 0.0f ? colliderSize.x : std::abs(scale.x)) * 0.5f;
	float halfHeight = (colliderSize.y > 0.0f ? colliderSize.y : std::abs(scale.y)) * 0.5f;

	float centerX = pos.x + colliderOffset.x;
	float centerY = pos.y + colliderOffset.y;

	AABB box;
	box.minX = centerX - halfWidth;
	box.maxX = centerX + halfWidth;
	box.minY = centerY - halfHeight;
	box.maxY = centerY + halfHeight;

	return box;
}

void Entity2D::setColor(Color newColor)
{
	color.r = newColor.r;
	color.g = newColor.g;
	color.b = newColor.b;
}

void Entity2D::setAlpha(float alpha)
{
	if (alpha < 0)
		alpha = 0;
	if (alpha > 1.0f)
		alpha = 1.0f;

	color.a = alpha;
}
