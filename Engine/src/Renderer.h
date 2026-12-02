#pragma once
#include "Export.h"

#include "Window.h"
#include "Material.h"
#include "Vector2.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

class BASEGAME_API Renderer
{
private:
	glm::mat4x4 projection;
	glm::mat4x4 view;

	int screenWidth;
	int screenHeight;
	float aspectRatio;

public:
	Renderer();

	glm::vec4 GetViewport() const;

	Vector2 WorldToScreen(Vector2 worldPos) const;
	Vector2 ScreenToWorld(Vector2 screenPos) const;

	int GetWidth() const;
	int GetHeight() const;

	void Init(const int width, const int height);
	void Render();
	void Draw(int indices);

	void UpdateVBO(unsigned int vbo, const float* positions, int posSizeInBytes);

	void InitBuffers(const float* positions, int posSizeInBytes, const unsigned int* indices, int indicesSizeInBytes, unsigned int& vao, unsigned int& vbo, unsigned int& ibo, bool hasUvs);
	void BindVAO(unsigned int vao);
	void DeleteBuffers(unsigned int& vao, unsigned int& vbo, unsigned int& ibo);

	void SetVertexColor(float r, float g, float b, float a);

	glm::mat4x4 getProjectionMat4x4() const;
	glm::mat4x4 getViewMat4x4() const;
};

