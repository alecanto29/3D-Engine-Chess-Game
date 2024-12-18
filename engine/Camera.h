#pragma once

#include "Node.h"

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//C++
#include <string.h>

struct Camera : public Node {
	glm::mat4 projectionMatrix;

	Camera(const std::string& name, Node* parent, glm::mat4 localMatrix);

	glm::mat4 getProjectionMatrix() const;
	void setPerspective(float fov, float aspect, float nearPlane, float farPlane);
	void setOrthographic(float left, float right, float bottom, float top,
		float nearPlane, float farPlane);

	void render(const glm::mat4& finalMatrix) override;

	glm::mat4 getCameraMatrix() const; // ritorna l'inversa della matrice di worldCoordinates del nodo parent

	void translate(const glm::vec3& translation);
};

