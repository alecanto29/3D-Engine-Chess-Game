#pragma once

#include "Node.h"
#include "Material.h"
#include <glm/glm.hpp>

struct Mesh : public Node {
private: 
	Material* material = nullptr;

public: 
	Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix);

	void render(const glm::mat4& finalMatrix) override;

	
	void setMaterial(Material* material);

	
	Material* getMaterial() const;

};



