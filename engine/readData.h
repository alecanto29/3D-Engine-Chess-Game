#pragma once

// Node
#include "Node.h"
#include "Material.h"
#include "Mesh.h"
#include "Light.h"
#include "vertex.h"

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/packing.hpp>

// C++
#include <memory>
#include <cstring>
#include <vector>

class ReadData {
public:

   enum class LightSubtype : int {
      OMNI = 0,
      DIRECTIONAL,
      SPOT,
      LAST,
   };

   // Singleton pattern implementation
   static ReadData& getInstance() {
      static ReadData instance;
      return instance;
   }

   // Methods to read data
   Node* readNode(char* data, unsigned int position);

   Material* readMaterial(char* data, unsigned int position);

   Mesh* readMesh(char* data, unsigned int& position, const std::vector<Material*>& materials);

   Light* readLight(char* data, unsigned int& position);

   std::vector<Vertex*> tempVertices;

private:
   // Private constructor for Singleton
   ReadData() {}
};
