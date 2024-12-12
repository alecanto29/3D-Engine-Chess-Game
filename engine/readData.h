#pragma once


//Node
#include "Node.h"
#include "Material.h"
#include "Mesh.h"
#include "Light.h"

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/packing.hpp>

//C++
#include <memory>
#include <cstring>


Node* readNode(char* data, unsigned int position);
Material* readMaterial(char* data, unsigned int position);
Mesh* readMesh(char* data, unsigned int& position, const std::vector<Material*>& materials);
Light* readLight(char* data, unsigned int& position);

class OvMesh {
public:
   enum class Subtype : int {
      DEFAULT = 0,
      NORMALMAPPED,
      TESSELLATED,
      LAST,
   };
};

class OvLight {
public:
   enum class Subtype : int {
      OMNI = 0,
      DIRECTIONAL,
      SPOT,
      LAST,
   };
};


