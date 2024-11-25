
#include "Mesh.h"
#include <GL/freeglut.h>
#include <iostream>

Mesh::Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix)
    : Node({}, parent, localMatrix) { // Chiamata al costruttore di Node
    setName(name);
}

void Mesh::render(const glm::mat4& finalMatrix) {
    std::cout << "sono dentro render mesh" << std::endl;
    glm::vec3 vertices[] = {
        // Vertici frontali
        glm::vec3(-0.5f, -0.5f,  0.5f), // 0
        glm::vec3(0.5f, -0.5f,  0.5f), // 1
        glm::vec3(0.5f,  0.5f,  0.5f), // 2
        glm::vec3(-0.5f,  0.5f,  0.5f), // 3

        // Vertici posteriori
        glm::vec3(-0.5f, -0.5f, -0.5f), // 4
        glm::vec3(0.5f, -0.5f, -0.5f), // 5
        glm::vec3(0.5f,  0.5f, -0.5f), // 6
        glm::vec3(-0.5f,  0.5f, -0.5f), // 7
    };
    
    glBegin(GL_TRIANGLES);

    // Faccia frontale (2 triangoli)
    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
    glVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);

    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);
    glVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);

    // Faccia posteriore (2 triangoli)
    glVertex3f(vertices[4].x, vertices[4].y, vertices[4].z);
    glVertex3f(vertices[5].x, vertices[5].y, vertices[5].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);

    glVertex3f(vertices[4].x, vertices[4].y, vertices[4].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);
    glVertex3f(vertices[7].x, vertices[7].y, vertices[7].z);

    // Faccia superiore
    glVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);
    glVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);

    glVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);
    glVertex3f(vertices[7].x, vertices[7].y, vertices[7].z);

    // Faccia inferiore
    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
    glVertex3f(vertices[5].x, vertices[5].y, vertices[5].z);

    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[5].x, vertices[5].y, vertices[5].z);
    glVertex3f(vertices[4].x, vertices[4].y, vertices[4].z);

    // Faccia destra
    glVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
    glVertex3f(vertices[5].x, vertices[5].y, vertices[5].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);

    glVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
    glVertex3f(vertices[6].x, vertices[6].y, vertices[6].z);
    glVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);

    // Faccia sinistra
    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[4].x, vertices[4].y, vertices[4].z);
    glVertex3f(vertices[7].x, vertices[7].y, vertices[7].z);

    glVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
    glVertex3f(vertices[7].x, vertices[7].y, vertices[7].z);
    glVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);

    glEnd();
    std::cout << "Rendering Mesh con matrice combinata" << std::endl;

}