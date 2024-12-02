#include <GL/freeglut.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

#include "Light.h"

Light::Light(const std::string& name, Node* parent, int id)
    : Node({}, parent, glm::mat4(1.0f)) {

    setName(name);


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