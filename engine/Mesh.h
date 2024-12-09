#pragma once

#include "Node.h"
#include "Material.h"

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Mesh : public Node {
private: 
	Material* material = nullptr;
	unsigned int numChild;

public: 
	Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix, Material* material);
	Mesh();

	void render(const glm::mat4& finalMatrix) override;

	
	void setMaterial(Material* material);

	
	Material* getMaterial() const;

	void setnumChild(unsigned int num);

	unsigned int getnumChild() const; 

};



