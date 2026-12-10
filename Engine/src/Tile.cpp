#include "Tile.h"

Tile::Tile() 
{
	id = 0;
	walkable = false;
}

Tile::~Tile()
{
}

bool Tile::isWalkable()
{
	return walkable;
}

void Tile::walkability(bool bWalkable)
{
	walkable = bWalkable;
}

unsigned int Tile::getId()
{
	return id;
}

void Tile::setId(unsigned int id)
{
	this->id = id;
}
