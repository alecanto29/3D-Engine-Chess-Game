#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <iostream>

#include "Node.h"

Node::Node(std::vector<Node*> children, Node* parent, glm::mat4 modelMatrix)
   : children{ std::move(children) }, parent{ parent }, modelMatrix{ modelMatrix } {
}

glm::mat4 Node::getModelMatrix() const {
   return modelMatrix;
}

void Node::setModelMatrix(glm::mat4 newMat) {
   modelMatrix = newMat;
}

glm::mat4 Node::getWorldCoordinatesMatrix() const {
   return modelMatrix; // ritorna la matrice di posizione del modello?
}

Node* Node::getChild(int posizione) const {
   if (posizione >= children.size()) {
      std::cout << "error, position out of bound" << std::endl;
   }

   return children.at(posizione);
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

Node* Node::getParent() const {
   return parent;
}

void Node::setParent(Node* node) {
   parent = node;
}

unsigned int Node::getNumberOfChild() const {
   return static_cast<unsigned int>(children.size());
}

Node* Node::findByName(std::string name) {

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
void Node::render(glm::mat4 transform) {
   // TODO
}
