#pragma once

#include "Node.h"
#include <glm/glm.hpp>

struct Mesh : public Node {
	void render(glm::mat4 modelView) override;
};



