#pragma once


#include "Object.h"
#include <string>

class Texture : Object{

public:
   Texture(std::string name);
   ~Texture();


   //bool load(const std::string& filePath);

   // Funzione per creare una texture 2x2 RGB
   void createTexture();
   void render(const glm::mat4& finalMatrix);
   void release();

private:
   unsigned int texID;

};

