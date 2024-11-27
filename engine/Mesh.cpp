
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

    // Vertici del cubo
    glm::vec3 vertices[] = {
        // Faccia frontale
        glm::vec3(-0.5f, -0.5f,  0.5f), // 0
        glm::vec3(0.5f, -0.5f,  0.5f),  // 1
        glm::vec3(0.5f,  0.5f,  0.5f),  // 2
        glm::vec3(-0.5f,  0.5f,  0.5f), // 3

        // Faccia posteriore
        glm::vec3(-0.5f, -0.5f, -0.5f), // 4
        glm::vec3(0.5f, -0.5f, -0.5f),  // 5
        glm::vec3(0.5f,  0.5f, -0.5f),  // 6
        glm::vec3(-0.5f,  0.5f, -0.5f), // 7
    };

    // Indici per creare triangoli
    unsigned int indices[] = {
        // Faccia frontale
        0, 1, 2, 0, 2, 3,
        // Faccia posteriore
        4, 5, 6, 4, 6, 7,
        // Faccia superiore
        3, 2, 6, 3, 6, 7,
        // Faccia inferiore
        0, 1, 5, 0, 5, 4,
        // Faccia destra
        1, 5, 6, 1, 6, 2,
        // Faccia sinistra
        0, 4, 7, 0, 7, 3
    };

    // Carica la matrice finale (modello * vista * proiezione) in OpenGL
    glMatrixMode(GL_MODELVIEW);
    // Carica la matrice nel contesto OpenGL:
    glLoadMatrixf(glm::value_ptr(finalMatrix));

    // Renderizza il cubo
    glBegin(GL_TRIANGLES);
    for (unsigned int i = 0; i < sizeof(indices) / sizeof(unsigned int); i++) {
        glm::vec3 vertex = vertices[indices[i]];
        glColor3f((vertex.x + 0.5f), (vertex.y + 0.5f), (vertex.z + 0.5f));
        glVertex3f(vertex.x, vertex.y, vertex.z);
    }
    glEnd();

    std::cout << "Rendering Mesh completato con matrice combinata" << std::endl;

}