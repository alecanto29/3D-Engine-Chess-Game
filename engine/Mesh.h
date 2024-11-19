#pragma once

#include "Node.h"
#include <glm/glm.hpp>
#include <GL/freeglut.h>

struct Mesh : public Node {
	void render(glm::mat4 modelView) override;
};



