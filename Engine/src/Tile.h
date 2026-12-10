#pragma once

#include "Export.h"

class BASEGAME_API Tile
{
public:
	Tile();
	~Tile();

	bool isWalkable();
	void walkability(bool bWalkable);

	unsigned int getId();
	void setId(unsigned int id);

private:
	unsigned int id;
	bool walkable;
};