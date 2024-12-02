
#include "Mesh.h"
#include <GL/freeglut.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

Mesh::Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix)
    : Node({}, parent, localMatrix) { // Chiamata al costruttore di Node
    setName(name);
}

void Mesh::render(const glm::mat4& finalMatrix) {
    std::cout << "Sono dentro render mesh" << std::endl;

    

    // Carica la matrice finale (modello * vista * proiezione) in OpenGL
    glMatrixMode(GL_MODELVIEW);

    // Carica la matrice nel contesto OpenGL:
    glLoadMatrixf(glm::value_ptr(finalMatrix));

    //glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidCube(10);

    std::cout << "Rendering Mesh completato con matrice combinata" << std::endl;

}