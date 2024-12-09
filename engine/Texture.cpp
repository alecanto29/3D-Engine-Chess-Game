
// texture.cpp
#include "Texture.h"
//FreeGLUT
#include <GL/freeglut.h>

#include "iostream"



Texture::Texture(std::string name) : Object(name)  {
}

Texture::~Texture() {
   release();
}

// Define the 2x2 RGB bitmap (12 bytes, 4 pixels)
unsigned char bitmap[12] = {
    255, 0, 0,   // Red
    0, 255, 0,   // Green
    0, 0, 255,   // Blue
    255, 255, 255 // White
};


void Texture::createTexture() {

   // Generate and bind texture
   glGenTextures(1, &texID);
   glBindTexture(GL_TEXTURE_2D, texID);

   // Set texture parameters
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

   // Load texture content from the bitmap array
   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, bitmap);

}

void Texture::render(const glm::mat4& finalMatrix) {
   std::cout << "dentro render texture" << std::endl;
   glBindTexture(GL_TEXTURE_2D, texID);
   glEnable(GL_TEXTURE_2D);
}


void Texture::release() {
   
}

std::string Texture::getName() const {
   return name;
}
void Texture::setName(std::string& n) {
   name = n;
}
