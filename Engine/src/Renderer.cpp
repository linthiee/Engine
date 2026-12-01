#include "GL/glew.h"
#include "Renderer.h"

Renderer::Renderer()
{
	
}

Vector2 Renderer::WorldToScreen(Vector2 worldPos) const
{
	glm::vec4 clipSpace = projection * view * glm::vec4(worldPos.x, worldPos.y, 0.0f, 1.0f);
	glm::vec3 ndc = glm::vec3(clipSpace) / clipSpace.w;

	float screenX = (ndc.x + 1.0f) * 0.5f * static_cast<float>(screenWidth);
	float screenY = (1.0f - ndc.y) * 0.5f * static_cast<float>(screenHeight);

	return Vector2(screenX, screenY);
}

Vector2 Renderer::ScreenToWorld(Vector2 screenPos) const
{
	float ndcX = (2.0f * screenPos.x) / static_cast<float>(screenWidth) - 1.0f;
	float ndcY = 1.0f - (2.0f * screenPos.y) / static_cast<float>(screenHeight);

	glm::mat4 invVP = glm::inverse(projection * view);
	glm::vec4 worldPos = invVP * glm::vec4(ndcX, ndcY, 0.0f, 1.0f);

	if (worldPos.w != 0.0f)
		worldPos /= worldPos.w;

	return Vector2(worldPos.x, worldPos.y);
}

int Renderer::GetWidth() const
{
	return screenWidth;
}

int Renderer::GetHeight() const
{
	return screenHeight;
}

void Renderer::Init(const int width, const int height)
{
	screenWidth = width;
	screenHeight = height;
	float orthoSize = 5.0f;
	aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);

	projection = glm::ortho(-orthoSize * aspectRatio, orthoSize * aspectRatio, -orthoSize, orthoSize, 0.1f, 100.0f);
	view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::Render()
{
	glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::Draw(int indices)
{
	glDrawElements(GL_TRIANGLES, indices, GL_UNSIGNED_INT, nullptr);
}

void Renderer::UpdateVBO(unsigned int vbo, const float* positions, int posSizeInBytes)
{
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferSubData(GL_ARRAY_BUFFER, 0, posSizeInBytes, positions);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Renderer::InitBuffers(const float* positions, int posSizeInBytes, const unsigned int* indices, int indicesSizeInBytes, unsigned int& vao, unsigned int& vbo, unsigned int& ibo)
{
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, posSizeInBytes, positions, GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 7, (void*)0);

	glGenBuffers(1, &ibo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSizeInBytes, indices, GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 7, (void*)(2 * sizeof(float)));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 7, (void*)(5 * sizeof(float)));

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Renderer::BindVAO(unsigned int vao)
{
	glBindVertexArray(vao);
}

void Renderer::DeleteBuffers(unsigned int& vao, unsigned int& vbo, unsigned int& ibo)
{
	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);
	glDeleteBuffers(1, &ibo);
}

glm::mat4x4 Renderer::getProjectionMat4x4() const
{
	return projection;
}

glm::mat4x4 Renderer::getViewMat4x4() const
{
	return view;
}
