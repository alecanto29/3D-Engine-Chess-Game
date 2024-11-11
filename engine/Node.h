#pragma once

#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>

#include "Object.h"

class Node : public Object {
	std::vector<std::shared_ptr<Node>> children; // lista di puntatori ai nodi
	std::shared_ptr<Node> parent; // puntatore al nodo padre
	glm::mat4 modelMatrix; 

	Node(std::vector<std::shared_ptr<Node>> children, std::shared_ptr<Node> parent, glm::mat4 modelMatrix);

	glm::mat4 getModelMatrix() const;
	void setModelMatrix(glm::mat4 mat);

	glm::mat4 getWorldCoordinatesMatrix() const;

	std::shared_ptr<Node> getChild(int posizione) const;
	void addChild(std::shared_ptr<Node> child);
	void removeChild(std::shared_ptr<Node> nodeToRemove);

	std::shared_ptr<Node> getParent() const;
	void setParent(std::shared_ptr<Node> node);

	unsigned int getNumberOfChild() const;

	std::shared_ptr<Node> findByName(std::string name);

	void render(glm::mat4) override;
};

