#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>

#include "Object.h"

class Node : public Object {
	std::vector<Node*> children; // lista di puntatori ai nodi
	Node* parent; // puntatore al nodo padre
	glm::mat4 modelMatrix;

public:
	Node(std::vector<Node*> children, Node* parent, glm::mat4 modelMatrix);

	glm::mat4 getModelMatrix() const;
	void setModelMatrix(glm::mat4 mat);

	glm::mat4 getWorldCoordinatesMatrix() const;

	Node* getChild(int posizione) const;
	void addChild(Node* child);
	void removeChild(Node* nodeToRemove);

	Node* getParent() const;
	void setParent(Node* node);

	unsigned int getNumberOfChild() const;

	Node* findByName(std::string name);

	virtual void render(glm::mat4);
};
