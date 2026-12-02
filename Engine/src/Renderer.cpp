#include "GL/glew.h"
#include "Renderer.h"

Renderer::Renderer()
{

}

glm::vec4 Renderer::GetViewport() const
{
	return glm::vec4(0.0f, 0.0f, static_cast<float>(screenWidth), static_cast<float>(screenHeight));
}

Vector2 Renderer::ScreenToWorld(Vector2 screenPos) const
{
	glm::vec4 viewport = GetViewport();

	if (viewport.z <= 0.0f || viewport.w <= 0.0f)
		return Vector2(0.0f, 0.0f);

	glm::vec3 glScreenPos(screenPos.x, viewport.w - screenPos.y, 0.0f);
	glm::vec3 worldPos = glm::unProject(glScreenPos, view, projection, viewport);

	return Vector2(worldPos.x, worldPos.y);
}

Vector2 Renderer::WorldToScreen(Vector2 worldPos) const
{
	glm::vec4 viewport = GetViewport();

	if (viewport.z <= 0.0f || viewport.w <= 0.0f)
		return Vector2(0.0f, 0.0f);

	glm::vec3 glScreenPos = glm::project(glm::vec3(worldPos.x, worldPos.y, 0.0f), view, projection, viewport);

	return Vector2(glScreenPos.x, viewport.w - glScreenPos.y);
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

void Renderer::InitBuffers(const float* positions, int posSizeInBytes, const unsigned int* indices, int indicesSizeInBytes, unsigned int& vao, unsigned int& vbo, unsigned int& ibo, bool hasUvs)
{
	int stride = hasUvs ? sizeof(float) * 7 : sizeof(float) * 5;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, posSizeInBytes, positions, GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);

	glGenBuffers(1, &ibo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSizeInBytes, indices, GL_DYNAMIC_DRAW);

	if (hasUvs)
	{
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(5 * sizeof(float)));
	}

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

void Renderer::SetVertexColor(float r, float g, float b, float a)
{
	glVertexAttrib4f(1, r, g, b, a);
}

glm::mat4x4 Renderer::getProjectionMat4x4() const
{
	return projection;
}

glm::mat4x4 Renderer::getViewMat4x4() const
{
	return view;
}
