
#include "Camera.h"
#include <iostream>
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

Camera::Camera(const std::string& name, Node* parent, glm::mat4 modelMatrix)
    : Node({}, parent, modelMatrix) {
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
    // La logica di rendering per la camera potrebbe essere diversa, perché la camera non è un oggetto visibile.
    std::cout << "Configurazione della Camera con matrice combinata" << std::endl;

    glLoadMatrixf(glm::value_ptr(projectionMatrix));
    // Se vuoi aggiornare le impostazioni della vista o fare operazioni di visualizzazione,
    // usa la matrice `combinedMat` per configurare la camera.
    // Ad esempio:
    // viewMatrix = glm::inverse(combinedMat);
}

// ritorna l'inversa della matrice di worldCoordinates del nodo parent
glm::mat4 Camera::getCameraMatrix() const {
    if (getParent()) {
        // Calcola la matrice di vista inversa
        return glm::inverse(getParent()->getWorldMatrix());
    }
    return glm::mat4(1.0f); // Matrice identità se non c'è un parent
}