#include "Tile.h"

Tile::Tile() : Sprite()
{
	id = 0;
	walkable = true;
}

Tile::Tile(Renderer* renderer, TextureImporter* sharedTexture, float pixelsPerUnit, unsigned int id, bool walkable)
	: Sprite(renderer, sharedTexture, pixelsPerUnit)
{
	this->id = id;
	this->walkable = walkable;
}

Tile::~Tile()
{
}

bool Tile::isWalkable() const
{
	return walkable;
}

void Tile::walkability(bool bWalkable)
{
	walkable = bWalkable;
}

unsigned int Tile::getId() const
{
	return id;
}

void Tile::setId(unsigned int id)
{
	this->id = id;
}
