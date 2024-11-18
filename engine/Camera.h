#pragma once

#include "Node.h"
#include <glm/glm.hpp>

struct Camera : public Node {
	glm::mat4 projectionMatrix;

	glm::mat4 getProjectionMatrix() const;
	void setProjectionMatrix(glm::mat4 mat);

	void render(glm::mat4 modelView) override;

	glm::mat4 getViewMatrix(); // ritorna l'inversa della matrice di worldCoordinates del nodo parent
};

