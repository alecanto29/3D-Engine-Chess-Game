#pragma once

// GLM (OpenGL Mathematics)
#include <glm/glm.hpp>
#include <glm/gtc/packing.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// C++ Standard Library
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <string>

// Main Imports
#include "readData.h"
#include "Object.h"
#include "Material.h"
#include "Node.h"
#include "Mesh.h"
#include "Light.h"

extern std::vector<Object*> objects;
extern std::vector<Material*> materials;
extern std::vector<Node*> nodes;
extern std::vector<Mesh*> meshes;
extern std::vector<Light*> lights;

extern glm::vec4 sceneDimensionMax;
extern glm::vec4 sceneDimensionMin;

// OvObject Class Declaration
class OvObject {
public:
    enum class Type : int {
        OBJECT = 0,
        NODE,
        OBJECT2D,
        OBJECT3D,
        LIST,
        BUFFER,
        SHADER,
        TEXTURE,
        FILTER,
        MATERIAL,
        FBO,
        QUAD,
        BOX,
        SKYBOX,
        FONT,
        CAMERA,
        LIGHT,
        BONE,
        MESH,
        SKINNED,
        INSTANCED,
        PIPELINE,
        EMITTER,
        ANIM,
        PHYSICS,
        LAST,
    };
};

// Function Declarations
bool checkParameters(int argc, char* argv[]);
std::string extractPath(const std::string& fullPath);
