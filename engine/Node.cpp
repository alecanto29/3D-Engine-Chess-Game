#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <iostream>

#include "Node.h"

Node::Node(std::vector<Node*> children = {}, Node* parent = nullptr, glm::mat4 modelMatrix = glm::mat4(1.0f))
    : children{ std::move(children) }, parent{ parent }, modelMatrix{ modelMatrix } {}

void Node::pass(glm::mat4 viewMat, glm::mat4 modelMat) {
    glm::mat4 combinedMat = viewMat * (modelMat * getModelMatrix());

    this->render(combinedMat);
    
    for (Node* child : getChildren()) {
        if (child) {
            child->pass(viewMat, combinedMat);
        }
    }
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

glm::mat4 Node::getModelMatrix() const {
   return modelMatrix;
}

void Node::setModelMatrix(const glm::mat4& newModelMatrix) {
    modelMatrix = newModelMatrix;
}

glm::mat4 Node::getWorldCoordinatesMatrix() const {
    if (parent) {
        return parent->getWorldCoordinatesMatrix() * modelMatrix;
    }
    return modelMatrix;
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






