
#include "Mesh.h"

//FreeGLUT
#include <GL/freeglut.h>

//C++
#include <iostream>

#include <glm/gtc/type_ptr.hpp>


Mesh::Mesh(const std::string& name, Node* parent, glm::mat4 localMatrix, Material* mat)
    : Node(name, {}, parent, localMatrix) { // Chiamata al costruttore di Node
    setName(name);
    material = mat;
}

// Metodo per impostare il materiale
void Mesh::setMaterial(Material* material) {
    this->material = material;
}

// Metodo per ottenere il materiale
Material* Mesh::getMaterial() const {
    return material;
}

void Mesh::addVertex(Vertex* v, int lod) {
    if (vertices.size() <= lod) {
        std::vector<Vertex*> tempVec;
        tempVec.push_back(v);
        vertices.push_back(tempVec);
    }
    else
        vertices.at(lod).push_back(v);
}

std::vector<Vertex*> Mesh::getVertices(int lod) {
    return vertices.at(lod);
}

void Mesh::render(const glm::mat4& finalMatrix) {
    std::cout << "Sono dentro render mesh" << std::endl;


    if (material) {
        std::cout << "Applicazione del materiale alla mesh: " << getName() << std::endl;
        material->render(finalMatrix);
    }
    else {
        std::cout << "Nessun materiale associato alla mesh: " << getName() << std::endl;
    }


    // Carica la matrice finale (modello * vista * proiezione) in OpenGL
    glMatrixMode(GL_MODELVIEW);

    // Carica la matrice nel contesto OpenGL:
    glLoadMatrixf(glm::value_ptr(finalMatrix));

    glFrontFace(GL_CCW);
    glBegin(GL_TRIANGLES);
    //render with the scale
    for (Vertex* v : vertices.at(lod)) {
        //glColor4fv();
        glNormal3fv(glm::value_ptr(v->getNormal()));
        glTexCoord2fv(glm::value_ptr(v->getTextureCoordinates()));
        glVertex3fv(glm::value_ptr(v->getPosition()));
    }
    glEnd();

    std::cout << "Rendering Mesh completato con matrice combinata" << std::endl;

}


