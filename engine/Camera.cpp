
#include "Camera.h"
#include <iostream>

glm::mat4 Camera::getProjectionMatrix() const {
   return projectionMatrix;
}

void Camera::setProjectionMatrix(glm::mat4 mat) {
   projectionMatrix = mat;
}

void Camera::render(const glm::mat4& finalMatrix){
    // La logica di rendering per la camera potrebbe essere diversa, perché la camera non è un oggetto visibile.
    std::cout << "Configurazione della Camera con matrice combinata" << std::endl;

    // Se vuoi aggiornare le impostazioni della vista o fare operazioni di visualizzazione,
    // usa la matrice `combinedMat` per configurare la camera.
    // Ad esempio:
    // viewMatrix = glm::inverse(combinedMat);
}

// ritorna l'inversa della matrice di worldCoordinates del nodo parent
glm::mat4 Camera::getCameraMatrix() const{
    if (getParent()) {
        return glm::inverse(getParent() ->getWorldMatrix()) * projectionMatrix;
    }
    return glm::mat4(1.0f); // Ritorna una matrice identità se non ha un parent

}