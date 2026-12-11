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
	TileMap(Renderer* renderer, float pixelsPerUnit = 32.0f);

	~TileMap();

	Tile* tile(unsigned int uiId);

	void setTile(Tile* rkTile);
	Tile* createTile(unsigned int id, Vector2 pixelPos, bool walkable = true);
	Tile* createTile(unsigned int id, Vector2 pixelPos, TextureImporter* texture, bool walkable = true);

	void setMapTileId(int layer, unsigned int uiCol, unsigned int uiRow, unsigned int uiId);
	unsigned int getMapTileId(int layer, unsigned int col, unsigned int row) const;

	void setDimensions(float width, float heigth);
	void setTileDimensions(float tileWidth, float tileHeigth);
	void setTexture(const char* texturePath);
	void addLayer();

	unsigned int getWidth() const { return width; }
	unsigned int getHeight() const { return height; }
	unsigned int getLayerCount() const { return static_cast<unsigned int>(tileMapGrid.size()); }

	void Draw();
	bool importTileMap(const std::string& filePath);
	bool checkCollision(Entity2D& object);

	Tile* findSolidTile(unsigned int col, unsigned int row);
	Tile* findHazardTile(unsigned int col, unsigned int row);

	void Destroy();

private:
	Vector2 getTileWorldPos(unsigned int col, unsigned int row) const;
	std::string resolveRelativePath(const std::string& baseFile, const std::string& relativePath) const;

	std::vector<Tile*> tiles;
	std::vector<std::vector<std::vector<unsigned int>>> tileMapGrid;

	std::vector<TextureImporter*> tilesetTextures;

	unsigned int width;
	unsigned int height;

	float tileWidth;
	float tileHeight;
	float pixelsPerUnit;
};

