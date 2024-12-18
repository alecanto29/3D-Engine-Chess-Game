#pragma once

#include "Object.h"

//GLM
#include <glm/glm.hpp>

//C++
#include <vector>
#include <string>



class Node : public Object {
private:
	std::vector<Node*> children; // lista di puntatori ai nodi
	Node* parent; // puntatore al nodo padre
	unsigned int numChildren;


protected:
	glm::mat4 localMatrix;

public:

	//costruttore e distruttore
	Node(std::string name, std::vector<Node*> children = {}, Node* parent = nullptr, glm::mat4 modelMatrix = glm::mat4(1.0f));
	Node()=default;

	virtual ~Node() = default;


	virtual void render(const glm::mat4& finalMatrix);
	/////////////////////
	// Getter e setter //
    /////////////////////

	glm::mat4 getWorldMatrix() const;
	void setWorldMatrix(const glm::mat4& newWorldMatrix);

	Node* findByID(int id);

	glm::mat4 getLocalMatrix() const;
	void setLocalMatrix(const glm::mat4& newModelMatrix);

	Node* getChild(int posizione) const; 
	void addChild(Node* child);
	void removeChild(Node* nodeToRemove);

	const std::vector<Node*>& getChildren() const;
	void setChildren(const std::vector<Node*>& newChildren);

	Node* getParent() const;
	void setParent(Node* newParent);

	Node* findByName(const std::string& name);

	void setnumChildren(unsigned int num);

	unsigned int getnumChildren() const;


};
