
#include "Camera.h"

//FreeGLUT
#include <GL/freeglut.h>

//C++
#include <iostream>



Camera::Camera(const std::string& name, Node* parent, glm::mat4 modelMatrix)
    : Node(name, {}, parent, modelMatrix) {
    setName(name);
}

glm::mat4 Camera::getProjectionMatrix() const {
   return projectionMatrix;
}

void Camera::setPerspective(float fov, float aspect, float nearPlane, float farPlane) {
    projectionMatrix = glm::perspective(glm::radians(fov), aspect, nearPlane,
        farPlane);
}

void Camera::setOrthographic(float left, float right, float bottom, float top,
    float nearPlane, float farPlane) {
    projectionMatrix = glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}

void Camera::render(const glm::mat4& finalMatrix){
    std::cout << "Configurazione della Camera" << std::endl;

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projectionMatrix));
    glMatrixMode(GL_MODELVIEW);

}

// ritorna l'inversa della matrice di worldCoordinates del nodo parent
glm::mat4 Camera::getCameraMatrix() const {
    if (getParent()) {
        // Calcola la matrice di vista inversa
        return glm::inverse(getParent()->getWorldMatrix());
    }
    return glm::mat4(1.0f); // Matrice identità se non c'è un parent
}


void Camera::translate(const glm::vec3& translation) {     
    //Applica la traslazione alla matrice locale
    projectionMatrix = glm::translate(projectionMatrix, translation);
    std::cout << "localMatrix aggiornata:" << std::endl;
}
