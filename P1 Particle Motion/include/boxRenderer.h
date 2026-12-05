#ifndef BOX_RENDERER_H
#define BOX_RENDERER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

class boxRenderer {
public:
	boxRenderer(const std::vector<glm::vec3>& vertices, const std::vector<unsigned int>& indices);
	~boxRenderer();

	const void drawCube();
	void swapBuffers();
private:
	GLuint VAO;
	GLuint VBO;
	GLuint EBO;
	GLuint indexCount;
};

#endif