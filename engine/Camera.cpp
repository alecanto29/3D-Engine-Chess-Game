
#include "Camera.h"

glm::mat4 Camera::getProjectionMatrix() const {
   return projectionMatrix;
}

void Camera::setProjectionMatrix(glm::mat4 mat) {
   projectionMatrix = mat;
}

void Camera::render(glm::mat4){
   //TO DO
}

// ritorna l'inversa della matrice di worldCoordinates del nodo parent
glm::mat4 Camera::getViewMatrix() {
   
}