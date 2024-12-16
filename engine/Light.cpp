
#include "Light.h"

//FreeGLUT
#include <GL/freeglut.h>

//C++
#include <iostream>


Light::Light(const std::string& name, Node* parent, int id)
    : Node(name, {}, parent, glm::mat4(1.0f)) {

    setName(name);
}

// Setters
void Light::setType(LightType type, const std::string& name) {
   this->type = type;
}

void Light::setColor(const glm::vec3& color) {
   this->color = color;
}

void Light::setDirection(const glm::vec3& direction) {
   this->direction = direction;
}

void Light::setPosition(const glm::vec3& position) {
   this->position = position;
}

void Light::setAttenuation(const glm::vec3& attenuation) {
   this->attenuation = attenuation;
}

void Light::setCutoff(float cutoff) {
   this->cutoffAngle = cutoff;
}

// Getters
Light::LightType Light::getType() const {
   return type;
}

glm::vec3 Light::getColor() const {
   return color;
}

glm::vec3 Light::getDirection() const {
   return direction;
}

glm::vec3 Light::getPosition() const {
   return position;
}

glm::vec3 Light::getAttenuation() const {
   return attenuation;
}

float Light::getCutoff() const {
   return cutoffAngle;
}

void Light::apply() const {

}

void Light::render(const glm::mat4& finalMatrix) {

    // Applica la matrice finale (modello * vista * proiezione)
    glMatrixMode(GL_MODELVIEW);

    // Imposta proprietà del materiale
    GLfloat ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat diffuse[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat emission[] = { 1.0f, 0.0f, 0.0f, 1.0f };
    //glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);


}