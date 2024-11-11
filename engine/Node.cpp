
#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>

#include "Node.h"



Node::Node(std::vector<std::shared_ptr<Node>> children, std::shared_ptr<Node> parent, glm::mat4 modelMatrix)
    : children{ std::move(children) }, parent{ std::move(parent) }, modelMatrix{ modelMatrix } {
}

glm::mat4 Node::getModelMatrix() const {

}
void Node::setModelMatrix(glm::mat4 mat) {

}

glm::mat4 Node::getWorldCoordinatesMatrix() const {

}

std::shared_ptr<Node> Node::getChild(int posizione) const {

}
void Node::addChild(std::shared_ptr<Node> child) {

}
void Node::removeChild(std::shared_ptr<Node> nodeToRemove) {

}

std::shared_ptr<Node> Node::getParent() const {

}
void Node::setParent(std::shared_ptr<Node> node) {

}

unsigned int Node::getNumberOfChild() const {

}

std::shared_ptr<Node> Node::findByName(std::string name) {

}

void Node::render(glm::mat4) override {

}