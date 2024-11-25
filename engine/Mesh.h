#pragma once

#include "Node.h"
#include <glm/glm.hpp>
#include <GL/freeglut.h>

struct Mesh : public Node {
	void render(const glm::mat4& finalMatrix) override;
};



