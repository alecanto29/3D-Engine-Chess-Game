#pragma once

#include "Node.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Camera : public Node {
	glm::mat4 projectionMatrix;

	glm::mat4 getProjectionMatrix() const;
	void setPerspective(float fov, float aspect, float nearPlane, float farPlane);
	void setOrthographic(float left, float right, float bottom, float top,
		float nearPlane, float farPlane);

	void render(const glm::mat4& finalMatrix) override;

	glm::mat4 getCameraMatrix() const; // ritorna l'inversa della matrice di worldCoordinates del nodo parent
};

