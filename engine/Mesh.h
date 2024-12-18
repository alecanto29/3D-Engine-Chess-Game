#pragma once

#include "Node.h"
#include "Material.h"
#include "vertex.h"

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Mesh : public Node {
private: 
	Material* material = nullptr;
	std::vector<std::vector<Vertex*>> vertices;
	int lod = 0;
	

public: 
	Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix, Material* material);
	Mesh();

	void render(const glm::mat4& finalMatrix) override;

	
	void setMaterial(Material* material);

	
	Material* getMaterial() const;

	void addVertex(Vertex* v, int lod);

	std::vector<Vertex*> getVertices(int lod);


};



