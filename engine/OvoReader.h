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
#include "keyValueStack.h"


// OvObject Class Declaration
class OvoReader {
private:
    /*
    std::vector<Mesh*> meshes;
    std::vector<Light*> lights;
    */
    std::vector<Material*> materials;
    std::vector<Node*> nodes;

    KeyValueStack kvStack;

    void graph_creator(Node* node);
    std::string extractPath(const std::string& fullPath);

public:
    OvoReader() = default;
    Node* reader(const std::string& paramFile);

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


