#pragma once

#include "Node.h"
#include <glm/glm.hpp>

struct Camera : public Node {
	glm::mat4 projectionMatrix;

	glm::mat4 getProjectionMatrix() const;
	void setProjectionMatrix(glm::mat4 mat); //prospettica o ortografica

	void render(const glm::mat4& finalMatrix) override;

	glm::mat4 getCameraMatrix() const; // ritorna l'inversa della matrice di worldCoordinates del nodo parent
};

