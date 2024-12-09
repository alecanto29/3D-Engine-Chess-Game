#pragma once

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/packing.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//C++
#include <iostream>
#include <memory>
#include <vector>
#include <map>

//Main Import
#include "object.h"
#include "node.h"
#include "material.h"
//#include "texture.h"
#include "mesh.h"
#include "camera.h"
#include "light.h"
//#include "keyValueStack.h"
#include "readData.h"

#define APP_NAME "OVO Reader v0.8.1r"
#define MAT2STR(m) std::cout << "   Matrix  . . . :  \t" << m[0][0] << "\t" << m[1][0] << "\t" << m[2][0] << "\t" << m[3][0] << std::endl \
                           << "                    \t" << m[0][1] << "\t" << m[1][1] << "\t" << m[2][1] << "\t" << m[3][1] << std::endl \
                           << "                    \t" << m[0][2] << "\t" << m[1][2] << "\t" << m[2][2] << "\t" << m[3][2] << std::endl \
                           << "                    \t" << m[0][3] << "\t" << m[1][3] << "\t" << m[2][3] << "\t" << m[3][3] << std::endl 

extern std::vector<Object*> objects;
extern std::vector<Material*> materials;
extern std::vector<Node*> nodes;
extern std::vector<Mesh*> meshes;
extern std::vector<Light*> lights;

extern glm::vec4 sceneDimensionMax;
extern glm::vec4 sceneDimensionMin;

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

bool checkParamters(int argc, char* argv[]);
int reader(char* paramfile);


