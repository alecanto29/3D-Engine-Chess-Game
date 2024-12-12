#include "ovoreader.h"
#include "keyValueStack.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>

std::vector<Object*> objects;
std::vector<Material*> materials;
std::vector<Node*> nodes;
std::vector<Mesh*> meshes;
std::vector<Light*> lights;


// Function to check if the command line parameters are correct
bool checkParameters(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        std::cout << "Render the content of an OVO file" << std::endl << std::endl;
        std::cout << "Syntax:" << std::endl;
        std::cout << "   ovoreader [filename.ovo]" << std::endl << std::endl;
        return false;
    }
    return true;
}

// Function to extract the path from a full file path
std::string extractPath(const std::string& fullPath) {
    size_t lastSlash = fullPath.find_last_of("/\\");
    if (lastSlash == std::string::npos) {
        return fullPath; // Return the original path if no separator is found
    }
    return fullPath.substr(0, lastSlash + 1);
}

// Main function to read the OVO file
int reader(const std::string& paramFile) {
    // Open the file for reading
    std::ifstream dat(paramFile, std::ios::binary);
    if (!dat) {
        std::cerr << "ERROR: unable to open file '" << paramFile << "'" << std::endl;
        return 1;
    }

    // Extract the path for materials
    std::string pathMaterial = extractPath(paramFile);

    KeyValueStack kvStack;

    std::cout.precision(2);
    std::cout << std::fixed;

    unsigned int chunkId, chunkSize;
    while (dat.read(reinterpret_cast<char*>(&chunkId), sizeof(chunkId))) {
        dat.read(reinterpret_cast<char*>(&chunkSize), sizeof(chunkSize));
        if (dat.eof() || chunkSize == 0) break;

        std::vector<char> data(chunkSize); // Use std::vector for safer buffer management
        if (!dat.read(data.data(), chunkSize)) {
            std::cerr << "ERROR: unable to read from file '" << paramFile << "'" << std::endl;
            return 2;
        }

        unsigned int versionId;
        unsigned int position = 0;

        switch (static_cast<OvObject::Type>(chunkId)) {
        case OvObject::Type::OBJECT:
            // Process an OBJECT chunk
            memcpy(&versionId, data.data() + position, sizeof(versionId));
            position += sizeof(versionId);
            break;

        case OvObject::Type::NODE: {
            Node* node = readNode(data.data(), position);
            int key = kvStack.firstId();
            if (key > -1) {
                Node* parent = nodes[0]->findByID(key);
                if (parent) {
                    node->setParent(parent);
                    parent->addChild(node);
                }
                kvStack.decrementValue(key);
            }
            if (node->getNumberOfChild() > 0) {
                kvStack.push(node->getID(), node->getNumberOfChild());
            }
            nodes.push_back(node);
        } break;

        case OvObject::Type::MATERIAL: {
            Material* material = readMaterial(data.data(), position);
            materials.push_back(material);
        } break;

        case OvObject::Type::MESH:
        case OvObject::Type::SKINNED: {
            Mesh* mesh = readMesh(data.data(), position, materials);
            int key = kvStack.firstId();
            if (key > -1) {
                Node* parent = nodes[0]->findByID(key);
                if (parent) {
                    mesh->setParent(parent);
                    parent->addChild(mesh);
                }
                kvStack.decrementValue(key);
            }
            if (mesh->getNumberOfChild() > 0) {
                kvStack.push(mesh->getID(), mesh->getNumberOfChild());
            }

            meshes.push_back(mesh);
        } break;

        case OvObject::Type::LIGHT: {
            Light* light = readLight(data.data(), position);
            int key = kvStack.firstId();
            if (key > -1) {
                Node* parent = nodes[0]->findByID(key);
                if (parent) {
                    light->setParent(parent);
                    parent->addChild(light);
                }
                kvStack.decrementValue(key);
            }
            if (light->getNumberOfChild() > 0) {
                kvStack.push(light->getID(), light->getNumberOfChild());
            }
            lights.push_back(light);
        } break;

        case OvObject::Type::BONE:
            // Process a BONE chunk (currently not implemented)
            break;

        default:
            // Handle unknown chunk types
            std::cerr << "UNKNOWN]" << std::endl;
            std::cerr << "ERROR: corrupted or bad data in file '" << paramFile << "'" << std::endl;
            return 3;
        }
    }

    return 0;
}
