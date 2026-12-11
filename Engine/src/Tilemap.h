#pragma once

#include "Tile.h"
#include "Sprite.h"
#include "Export.h"

#include <string>
#include <vector>

class BASEGAME_API TileMap : public Entity2D
{
public:
	TileMap();
	~TileMap();

	const Tile& tile(unsigned int uiId);

	void setTile(const Tile& rkTile);
	void setMapTileId(int layer, unsigned int uiCol, unsigned int uiRow, unsigned int uiId);
	void setDimensions(float width, float heigth);
	void setTileDimensions(float tileWidth, float tileHeigth);
	void setTexture(const Sprite& rkTexture);

	void draw(Renderer& rkRenderer);
	bool importTileMap(std::string filePath, Renderer& rkRenderer);
	void checkCollision(Entity2D& object);

private:
	std::vector<Tile> tiles;
	std::vector<Tile**> tileMapGrid;

	unsigned int width;
	unsigned int height;

	float tileWidth;
	float tileHeight;

	Sprite texture;

	float imageWidth;
	float imageHeight;

	float convertedPosX;
	float convertedPosY;

	std::string _imagePath;
};

