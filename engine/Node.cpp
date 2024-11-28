#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <iostream>

#include "Node.h"

//costruttore
Node::Node(std::vector<Node*> children = {}, Node* parent = nullptr, glm::mat4 modelMatrix = glm::mat4(1.0f))
    : children{ std::move(children) }, parent{ parent }, localMatrix{ modelMatrix } {}

/*Il metodo pass aggiorna le matrici di tutti i nodi direttamente collegati
al nodo da cui viene chiamato. in questo modo le trasformazioni vengono applicate
a tutta la composizione*/
void Node::pass(const glm::mat4& cameraMatrix, const glm::mat4& parentMatrix, List list) {
    glm::mat4 worldMatrix = parentMatrix * getLocalMatrix();

    this->render(cameraMatrix * worldMatrix);
    
    for (const auto& child : getChildren()) {
        if (child) {
           list.addElement(child);
            child->pass(cameraMatrix, worldMatrix, list);
        }
    }
}

void Node::render(const glm::mat4& finalMatrix) {
    // Implementazione vuota per i nodi generici
}

void Node::addChild(Node* newChild) {
    children.push_back(newChild);
}

void Node::removeChild(Node* childToRemove) {
    for (auto it = children.begin(); it != children.end(); ++it) {
        if (*it == childToRemove) {
            children.erase(it);
            break;
        }
    }
}

/////////////////////
// Getter e setter //
/////////////////////

glm::mat4 Node::getLocalMatrix() const {
   return localMatrix;
}

void Node::setLocalMatrix(const glm::mat4& newModelMatrix) {
    localMatrix = newModelMatrix;
}

glm::mat4 Node::getWorldMatrix() const {
    if (parent) {
        return parent->getWorldMatrix() * localMatrix;
    }
    return localMatrix;
}

Node* Node::getChild(int posizione) const {
   if (posizione >= children.size()) {
      std::cout << "error, position out of bound" << std::endl;
   }

   return children.at(posizione);
}

Node* Node::getParent() const {
   return parent;
}
void Node::setParent(Node* node) {
   parent = node;
}

unsigned int Node::getNumberOfChild() const {
   return static_cast<unsigned int>(children.size());
}

Node* Node::findByName(const std::string& name) {

   if (getName() == name) {
      return this;
   }

   // Itera sui figli e cerca ricorsivamente
   for (Node* child : children) {
      Node* result = child->findByName(name);
      if (result != nullptr) { 
         return result;
      }
   }

   return nullptr;
}

const std::vector<Node*>& Node::getChildren() const {
    return children;
}

void Node::setChildren(const std::vector<Node*>& newChildren) {
    children = newChildren;
}






