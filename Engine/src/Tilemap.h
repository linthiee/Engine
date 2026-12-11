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

	void SetTile(Tile* rkTile);
	Tile* CreateTile(unsigned int id, Vector2 pixelPos, bool walkable = true);
	Tile* CreateTile(unsigned int id, Vector2 pixelPos, TextureImporter* texture, bool walkable = true);

	void SetMapTileID(int layer, unsigned int uiCol, unsigned int uiRow, unsigned int uiId);
	unsigned int GetMapTileID(int layer, unsigned int col, unsigned int row) const;

	void SetDimensions(float width, float heigth);
	void SetTileDimensions(float tileWidth, float tileHeigth);
	void SetTexture(const char* texturePath);
	void AddLayer();

	unsigned int GetWidth() const { return width; }
	unsigned int GetHeight() const { return height; }
	unsigned int GetLayerCount() const { return static_cast<unsigned int>(tileMapGrid.size()); }

	void Draw();
	void DrawLayer(int layer);
	bool ImportTileMap(const std::string& filePath);
	bool CheckCollision(Entity2D& object);

	Tile* FindSolidTile(unsigned int col, unsigned int row);
	Tile* FindHazardTile(unsigned int col, unsigned int row);

	void Destroy();

private:
	Vector2 GetTileWorldPos(unsigned int col, unsigned int row) const;
	std::string ResolveRelativePath(const std::string& baseFile, const std::string& relativePath) const;

	std::vector<Tile*> tiles;
	std::vector<std::vector<std::vector<unsigned int>>> tileMapGrid;

	std::vector<TextureImporter*> tilesetTextures;

	unsigned int width;
	unsigned int height;

	float tileWidth;
	float tileHeight;
	float pixelsPerUnit;
};

