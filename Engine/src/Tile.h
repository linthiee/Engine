#pragma once

#include "Export.h"
#include "Sprite.h"

class BASEGAME_API Tile : public Sprite
{
public:
	Tile();
	Tile(Renderer* renderer, TextureImporter* sharedTexture, float pixelsPerUnit, unsigned int id, bool walkable = true, bool hazard = false);
	virtual ~Tile();

	bool isWalkable() const;
	void walkability(bool bWalkable);
	void setHazard(bool bHazard);

	bool isHazard() const;
	bool isBreakable() const;

	unsigned int getId() const;
	void setId(unsigned int id);

private:
	unsigned int id;
	bool walkable;
	bool hazard;
};
