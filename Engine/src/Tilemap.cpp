#include "Tilemap.h"
#include "tinyxml2.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

TileMap::TileMap() : Entity2D()
{
	width = 0;
	height = 0;
	tileWidth = 0.0f;
	tileHeight = 0.0f;
	pixelsPerUnit = 32.0f;
}

TileMap::TileMap(Renderer* renderer, float pixelsPerUnit) : Entity2D(renderer)
{
	width = 0;
	height = 0;
	tileWidth = 0.0f;
	tileHeight = 0.0f;
	this->pixelsPerUnit = (pixelsPerUnit > 0.0f) ? pixelsPerUnit : 32.0f;
}

TileMap::~TileMap()
{
	Destroy();
}

Tile* TileMap::tile(unsigned int uiId)
{
	for (int i = 0; i < tiles.size(); i++)
	{
		if (tiles[i] && tiles[i]->getId() == uiId)
			return tiles[i];
	}
	return nullptr;
}

void TileMap::SetTile(Tile* newTile)
{
	if (!newTile)
		return;

	for (int i = 0; i < tiles.size(); i++)
	{
		if (tiles[i] && tiles[i]->getId() == newTile->getId())
		{
			delete tiles[i];
			tiles[i] = newTile;
			return;
		}
	}

	tiles.push_back(newTile);
}

Tile* TileMap::CreateTile(unsigned int id, Vector2 pixelPos, bool walkable)
{
	TextureImporter* texture = tilesetTextures.empty() ? nullptr : tilesetTextures.back();
	return CreateTile(id, pixelPos, texture, walkable);
}

Tile* TileMap::CreateTile(unsigned int id, Vector2 pixelPos, TextureImporter* texture, bool walkable)
{
	if (!renderer || !texture || tileWidth <= 0.0f || tileHeight <= 0.0f)
		return nullptr;

	float imageWidth = static_cast<float>(texture->GetWidth());
	float imageHeight = static_cast<float>(texture->GetHeight());

	if (imageWidth <= 0.0f || imageHeight <= 0.0f)
		return nullptr;

	Tile* newTile = new Tile(renderer, texture, pixelsPerUnit, id, walkable);
	Frame tileFrame(pixelPos, Vector2(tileWidth, tileHeight), imageWidth, imageHeight);

	newTile->SetUVs(tileFrame);
	SetTile(newTile);

	return newTile;
}


void TileMap::SetMapTileID(int layer, unsigned int col, unsigned int row, unsigned int uiId)
{
	if (layer < 0 || static_cast<int>(layer) >= tileMapGrid.size())
		return;
	if (row >= height || col >= width)
		return;

	tileMapGrid[layer][row][col] = uiId;
}

unsigned int TileMap::GetMapTileID(int layer, unsigned int col, unsigned int row) const
{
	if (layer < 0 || static_cast<int>(layer) >= tileMapGrid.size())
		return 0;
	if (row >= height || col >= width)
		return 0;

	return tileMapGrid[layer][row][col];
}

void TileMap::SetDimensions(float width, float height)
{
	this->width = width;
	this->height = height;

	tileMapGrid.clear();
	if (width > 0.0f && height > 0.0f)
		AddLayer();
}

void TileMap::SetTileDimensions(float tileWidth, float tileHeight)
{
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
}

void TileMap::SetTexture(const char* texturePath)
{
	if (!texturePath)
		return;

	tilesetTextures.push_back(new TextureImporter(texturePath));
}

void TileMap::AddLayer()
{
	if (width == 0 || height == 0)
		return;

	tileMapGrid.emplace_back(height, std::vector<unsigned int>(width, 0));
}

Vector2 TileMap::GetTileWorldPos(unsigned int col, unsigned int row) const
{
	float worldTileWidth = tileWidth / pixelsPerUnit;
	float worldTileHeight = tileHeight / pixelsPerUnit;

	float mapLeft = pos.x - (static_cast<float>(width) * worldTileWidth) * 0.5f;
	float mapTop = pos.y + (static_cast<float>(height) * worldTileHeight) * 0.5f;

	float x = mapLeft + (static_cast<float>(col) + 0.5f) * worldTileWidth;
	float y = mapTop - (static_cast<float>(row) + 0.5f) * worldTileHeight;

	return Vector2(x, y);
}

std::string TileMap::ResolveRelativePath(const std::string& baseFile, const std::string& relativePath) const
{
	if (baseFile.find_last_of("/\\") != std::string::npos)
	{
		std::string combined = baseFile.substr(0, baseFile.find_last_of("/\\") + 1) + relativePath;
		if (std::ifstream(combined).good())
			return combined;
	}
	return relativePath;
}

void TileMap::Draw()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		DrawLayer(layer);
	}
}

void TileMap::DrawLayer(int layer)
{
	if (!material || !renderer)
		return;

	if (layer < 0)
		return;

	for (int i = 0; i < tiles.size(); i++)
	{
		if (tiles[i])
		{
			tiles[i]->setMaterial(material);
			tiles[i]->setColor(color);
			tiles[i]->setAlpha(color.a);
		}
	}

	for (unsigned int row = 0; row < height; row++)
	{
		for (unsigned int col = 0; col < width; col++)
		{
			unsigned int id = tileMapGrid[layer][row][col];
			if (id == 0)
				continue;

			Tile* currentTile = tile(id);
			if (!currentTile)
				continue;

			currentTile->setPos(GetTileWorldPos(col, row));
			currentTile->Draw();
		}
	}
}

bool TileMap::ImportTileMap(const std::string& filePath)
{
	if (!renderer)
		return false;

	Destroy();

	tinyxml2::XMLDocument doc;
	if (doc.LoadFile(filePath.c_str()) != tinyxml2::XML_SUCCESS)
	{
		std::cout << "TileMap Error: Could not load '" << filePath << "'." << std::endl;
		return false;
	}

	//cargando mapa y guardando dimensiones del mapa en tiles y tile size en pixeles
	tinyxml2::XMLElement* mapNode = doc.FirstChildElement("map");
	if (!mapNode)
		return false;

	SetDimensions(mapNode->UnsignedAttribute("width"), mapNode->UnsignedAttribute("height"));
	SetTileDimensions(mapNode->FloatAttribute("tilewidth"), mapNode->FloatAttribute("tileheight"));
	if (width == 0 || height == 0 || tileWidth <= 0.0f || tileHeight <= 0.0f)
		return false;

	//cargando todos los tilesets empotrados
	tinyxml2::XMLElement* tileset = mapNode->FirstChildElement("tileset");
	if (tileset == nullptr)
		return false;

	while (tileset != nullptr)
	{
		unsigned int firstGid = tileset->UnsignedAttribute("firstgid", 1);

		int tileCount = tileset->IntAttribute("tilecount");
		int columns = tileset->IntAttribute("columns");

		if (columns <= 0)
			return false;

		int rows = tileCount / columns;

		tinyxml2::XMLElement* image = tileset->FirstChildElement("image");
		if (image == nullptr || !image->Attribute("source"))
			return false;

		std::string imagePath = ResolveRelativePath(filePath, image->Attribute("source"));
		SetTexture(imagePath.c_str());
		TextureImporter* currentTexture = tilesetTextures.back();
		if (currentTexture->GetWidth() <= 0 || currentTexture->GetHeight() <= 0)
		{
			std::cout << "TileMap Error: Could not load tileset texture '" << imagePath << "'." << std::endl;
			Destroy();
			return false;
		}

		//guardas las tiles para el current tileset
		float tileX = 0.0f, tileY = 0.0f;
		unsigned int id = firstGid;
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < columns; j++)
			{
				CreateTile(id, Vector2(tileX, tileY), currentTexture, true);
				tileX += tileWidth;
				id++;
			}
			tileX = 0.0f;
			tileY += tileHeight;
		}

		//leer propiedad de la celda
		tinyxml2::XMLElement* currentTile = tileset->FirstChildElement("tile");
		while (currentTile != nullptr)
		{
			unsigned int localId = currentTile->UnsignedAttribute("id");
			Tile* targetTile = tile(firstGid + localId);

			tinyxml2::XMLElement* props = currentTile->FirstChildElement("properties");
			if (targetTile != nullptr && props != nullptr)
			{
				tinyxml2::XMLElement* prop = props->FirstChildElement("property");
				while (prop != nullptr)
				{
					const char* propName = prop->Attribute("name");
					if (propName != nullptr)
					{
						std::string name = propName;
						if (name == "walkable")
							targetTile->walkability(prop->BoolAttribute("value", true));
						else if (name == "hazard")
							targetTile->setHazard(prop->BoolAttribute("value", false));
					}

					prop = prop->NextSiblingElement("property");
				}
			}

			currentTile = currentTile->NextSiblingElement("tile");
		}

		tileset = tileset->NextSiblingElement("tileset");
	}

	//cargar layers
	tinyxml2::XMLElement* layer = mapNode->FirstChildElement("layer");
	if (layer == nullptr)
		return false;

	int layerCount = 0;
	while (layer != nullptr)
	{
		tinyxml2::XMLElement* data = layer->FirstChildElement("data");
		if (data == nullptr)
			return false;

		if (layerCount > 0)
			AddLayer();

		tinyxml2::XMLElement* tileData = data->FirstChildElement("tile");
		for (unsigned int y = 0; y < height; y++)
		{
			for (unsigned int x = 0; x < width; x++)
			{
				if (tileData == nullptr)
					break;

				unsigned int gid = tileData->UnsignedAttribute("gid", 0);
				if (gid != 0)
					SetMapTileID(layerCount, x, y, gid);

				tileData = tileData->NextSiblingElement("tile");
			}
		}

		layerCount++;
		layer = layer->NextSiblingElement("layer");
	}

	return true;
}

bool TileMap::CheckCollision(Entity2D& object)
{
	if (width == 0 || height == 0 || tileWidth <= 0.0f || tileHeight <= 0.0f)
		return false;

	float worldTileW = tileWidth / pixelsPerUnit;
	float worldTileH = tileHeight / pixelsPerUnit;
	float mapLeft = pos.x - (static_cast<float>(width) * worldTileW) * 0.5f;
	float mapTop = pos.y + (static_cast<float>(height) * worldTileH) * 0.5f;

	AABB objBox = object.getAABB();

	int leftCol = std::max(0, static_cast<int>(std::floor((objBox.minX - mapLeft) / worldTileW)));
	int rightCol = std::min(static_cast<int>(width) - 1, static_cast<int>(std::floor((objBox.maxX - 1e-4f - mapLeft) / worldTileW)));
	int topRow = std::max(0, static_cast<int>(std::floor((mapTop - objBox.maxY) / worldTileH)));
	int bottomRow = std::min(static_cast<int>(height) - 1, static_cast<int>(std::floor((mapTop - (objBox.minY + 1e-4f)) / worldTileH)));

	bool collided = false;

	for (int row = topRow; row <= bottomRow; row++)
	{
		for (int col = leftCol; col <= rightCol; col++)
		{
			Tile* hazardTile = FindHazardTile(static_cast<unsigned int>(col), static_cast<unsigned int>(row));
			if (hazardTile != nullptr)
			{
				hazardTile->setPos(GetTileWorldPos(static_cast<unsigned int>(col), static_cast<unsigned int>(row)));
				AABB hazardBox = hazardTile->getAABB();
				objBox = object.getAABB();

				float hazardOverlapX = std::min(objBox.maxX, hazardBox.maxX) - std::max(objBox.minX, hazardBox.minX);
				float hazardOverlapY = std::min(objBox.maxY, hazardBox.maxY) - std::max(objBox.minY, hazardBox.minY);

				if (hazardOverlapX > 0.0f && hazardOverlapY > 0.0f)
					object.setPos(object.getSpawnPos());
			}

			Tile* solidTile = FindSolidTile(static_cast<unsigned int>(col), static_cast<unsigned int>(row));

			if (!solidTile)
				continue;

			solidTile->setPos(GetTileWorldPos(static_cast<unsigned int>(col), static_cast<unsigned int>(row)));
			AABB tileBox = solidTile->getAABB();
			objBox = object.getAABB();

			float overlapX = std::min(objBox.maxX, tileBox.maxX) - std::max(objBox.minX, tileBox.minX);
			float overlapY = std::min(objBox.maxY, tileBox.maxY) - std::max(objBox.minY, tileBox.minY);

			if (overlapX <= 0.0f || overlapY <= 0.0f)
				continue;

			int pushX = ((objBox.minX + objBox.maxX) < (tileBox.minX + tileBox.maxX)) ? -1 : 1;
			int pushY = ((objBox.minY + objBox.maxY) < (tileBox.minY + tileBox.maxY)) ? -1 : 1;

			bool blockedX = FindSolidTile(static_cast<unsigned int>(col + pushX), static_cast<unsigned int>(row)) != nullptr;
			bool blockedY = FindSolidTile(static_cast<unsigned int>(col), static_cast<unsigned int>(row - pushY)) != nullptr;

			bool resolveX = (blockedX == blockedY) ? (overlapX < overlapY) : !blockedX;

			Vector2 objPos = object.getPos();
			if (resolveX)
				objPos.x += static_cast<float>(pushX) * overlapX;
			else
				objPos.y += static_cast<float>(pushY) * overlapY;

			object.setPos(objPos);
			collided = true;
		}
	}

	return collided;
}

Tile* TileMap::FindSolidTile(unsigned int col, unsigned int row)
{
	if (col >= width || row >= height)
		return nullptr;

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		Tile* currentTile = tile(tileMapGrid[layer][row][col]);

		if (currentTile && !currentTile->isWalkable())
			return currentTile;
	}
	return nullptr;
}

Tile* TileMap::FindHazardTile(unsigned int col, unsigned int row)
{
	if (col >= width || row >= height)
		return nullptr;

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		Tile* currentTile = tile(tileMapGrid[layer][row][col]);

		if (currentTile && currentTile->isHazard())
			return currentTile;
	}
	return nullptr;
}

void TileMap::Destroy()
{
	for (int i = 0; i < tiles.size(); i++)
		delete tiles[i];
	tiles.clear();

	tileMapGrid.clear();

	for (int i = 0; i < tilesetTextures.size(); i++)
		delete tilesetTextures[i];
	tilesetTextures.clear();

	width = 0;
	height = 0;
	tileWidth = 0.0f;
	tileHeight = 0.0f;
}
