#pragma once

#include "Node.h"
#include <glm/glm.hpp>

struct Mesh : public Node {
	Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix);
	void render(const glm::mat4& finalMatrix) override;

};



