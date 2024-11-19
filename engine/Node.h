#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>

#include "Object.h"

class Node : public Object {
private:
	std::vector<Node*> children; // lista di puntatori ai nodi
	Node* parent; // puntatore al nodo padre
	glm::mat4 modelMatrix;

public:
	Node(std::vector<Node*> children, Node* parent, glm::mat4 modelMatrix);

	void pass(glm::mat4 viewMat, glm::mat4 modelMat);

	/////////////////////
	// Getter e setter //
    /////////////////////

	glm::mat4 getWorldCoordinatesMatrix() const;

	Node* getChild(int posizione) const; 
	void addChild(Node* child);
	void removeChild(Node* nodeToRemove);

	unsigned int getNumberOfChild() const;

	const std::vector<Node*>& getChildren() const;
	void setChildren(const std::vector<Node*>& newChildren);

	Node* getParent() const;
	void setParent(Node* newParent);

	glm::mat4 getModelMatrix() const;
	void setModelMatrix(const glm::mat4& newModelMatrix);

	Node* findByName(const std::string& name);


};
