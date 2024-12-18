#include "readData.h"
#include <string>
#include <cstring>
#include <stdexcept> // Per lanciare eccezioni in caso di errori
#include <iostream>

Node* ReadData::readNode(char* data, unsigned int position) {
    // Node name:
    std::string nodeName(data + position);
    position += static_cast<unsigned int>(nodeName.length()) + 1;

    // Node matrix:
    glm::mat4 matrix;
    memcpy(&matrix, data + position, sizeof(glm::mat4));
    position += sizeof(glm::mat4);

    // Nr. of children nodes:
    unsigned int children;
    memcpy(&children, data + position, sizeof(unsigned int));
    position += sizeof(unsigned int);

    Node* node = new Node(nodeName, {}, nullptr, matrix);
    node->setnumChildren(children);
    return node;
}

Material* ReadData::readMaterial(char* data, unsigned int position) {
    Material* material = new Material();

    // Material name:
    std::string materialName(data + position);
    position += static_cast<unsigned int>(materialName.length()) + 1;
    material->setName(materialName);

    // Material term colors, starting with emissive:
    glm::vec4 emission, albedo;
    memcpy(&emission, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);
    material->setEmissiveColor(emission);

    // Albedo:
    memcpy(&albedo, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);

    // Roughness factor:
    float roughness;
    memcpy(&roughness, data + position, sizeof(float));
    position += sizeof(float);

    // Metalness factor:
    float metalness;
    memcpy(&metalness, data + position, sizeof(float));
    position += sizeof(float);

    // Transparency factor:
    float alpha;
    memcpy(&alpha, data + position, sizeof(float));
    position += sizeof(float);

    // Albedo texture filename, or [none] if not used:
    std::string textureName(data + position);
    position += static_cast<unsigned int>(textureName.length()) + 1;
    if (material->getTexture() != nullptr) {
        material->getTexture()->setName(textureName);
    }

    material->setAmbientColor(albedo * 0.2f);
    material->setDiffuseColor(albedo * 0.6f);
    material->setSpecularColor(albedo * 0.4f);
    material->setShininess((1 - sqrt(roughness)) * 128);

    // Normal map filename, or [none] if not used:
    std::string normalMapName(data + position);
    position += static_cast<unsigned int>(normalMapName.length()) + 1;

    // Height map filename, or [none] if not used:
    std::string heightMapName(data + position);
    position += static_cast<unsigned int>(heightMapName.length()) + 1;

    // Roughness map filename, or [none] if not used:
    std::string roughnessMapName(data + position);
    position += static_cast<unsigned int>(roughnessMapName.length()) + 1;

    // Metalness map filename, or [none] if not used:
    std::string metalnessMapName(data + position);
    position += static_cast<unsigned int>(metalnessMapName.length()) + 1;

    return material;
}

Mesh* ReadData::readMesh(char* data, unsigned int& position, const std::vector<Material*>& materials) {
    // Read the mesh name
    std::string meshName(data + position);
    position += static_cast<unsigned int>(meshName.length()) + 1;

    // Read the local matrix
    glm::mat4 localMatrix;
    memcpy(&localMatrix, data + position, sizeof(glm::mat4));
    position += sizeof(glm::mat4);

    // Create a new mesh with name and local matrix
    Mesh* mesh = new Mesh(meshName, nullptr, localMatrix, nullptr);

    // Number of child nodes (can be ignored for now)
    unsigned int childrenCount;
    memcpy(&childrenCount, data + position, sizeof(unsigned int));
    position += sizeof(unsigned int);
    mesh->setnumChildren(childrenCount);

    // Optional target node
    std::string targetName(data + position);
    position += static_cast<unsigned int>(targetName.length()) + 1;

    // Mesh subtype
    unsigned char subtype;
    memcpy(&subtype, data + position, sizeof(unsigned char));
    position += sizeof(unsigned char);

    // Material name
    std::string materialName(data + position);
    position += static_cast<unsigned int>(materialName.length()) + 1;

    // Associate the corresponding material
    Material* associatedMaterial = nullptr;
    for (const auto& material : materials) {
        if (material->getName() == materialName) {
            associatedMaterial = material;
            break;
        }
    }
    mesh->setMaterial(associatedMaterial);

    // Bounding sphere radius:
    float radius;
    memcpy(&radius, data + position, sizeof(float));
    position += sizeof(float);

    // Bounding box min corner:
    glm::vec3 bBoxMin;
    memcpy(&bBoxMin, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);

    // Skip bounding box max corner
    position += sizeof(glm::vec3);

    // Optional physics properties
    unsigned char hasPhysics;
    memcpy(&hasPhysics, data + position, sizeof(unsigned char));
    position += sizeof(unsigned char);

    // Read vertices and faces
    unsigned int LODs;
    memcpy(&LODs, data + position, sizeof(unsigned int));
    position += sizeof(unsigned int);

    std::cout << "\tLODs: " << LODs << std::endl;

    for (unsigned int l = 0; l < LODs; l++) {
        unsigned int vertices, faces;
        memcpy(&vertices, data + position, sizeof(unsigned int));
        position += sizeof(unsigned int);

        memcpy(&faces, data + position, sizeof(unsigned int));
        position += sizeof(unsigned int);

        std::cout << "\tNr. of vertices: " << vertices << "\n\tNr. of faces: " << faces << std::endl;

        for (unsigned int c = 0; c < vertices; c++) {
            glm::vec3 vertex;
            memcpy(&vertex, data + position, sizeof(glm::vec3));
            position += sizeof(glm::vec3);

            unsigned int normalData, textureData, tangentData;
            memcpy(&normalData, data + position, sizeof(unsigned int));
            position += sizeof(unsigned int);

            memcpy(&textureData, data + position, sizeof(unsigned int));
            position += sizeof(unsigned int);

            memcpy(&tangentData, data + position, sizeof(unsigned int));
            position += sizeof(unsigned int);

            glm::vec4 normal = glm::unpackSnorm3x10_1x2(normalData);
            Vertex* newVertex = new Vertex(vertex, glm::vec3(normal.x, normal.y, normal.z));
            glm::vec2 uv = glm::unpackHalf2x16(textureData);
            newVertex->setTextureCoordinates(uv);
            tempVertices.push_back(newVertex);
        }

        for (unsigned int c = 0; c < faces; c++) {
            unsigned int face[3];
            memcpy(face, data + position, sizeof(unsigned int) * 3);
            position += sizeof(unsigned int) * 3;

            for (int i = 0; i < 3; i++) {
                mesh->addVertex(tempVertices.at(face[i]), l);
            }
        }
        tempVertices.clear();
    }

    return mesh;
}

Light* ReadData::readLight(char* data, unsigned int& position) {
    // Read the light name
    std::string lightName(data + position);
    position += static_cast<unsigned int>(lightName.length()) + 1;

    // Light matrix
    glm::mat4 matrix;
    memcpy(&matrix, data + position, sizeof(glm::mat4));
    position += sizeof(glm::mat4);

    // Create a new Light object with name and matrix
    Light* light = new Light(lightName, nullptr, 0); // `nullptr` as parent and `0` as initial ID
    light->setLocalMatrix(matrix);

    // Number of child nodes
    unsigned int childrenCount;
    memcpy(&childrenCount, data + position, sizeof(unsigned int));
    position += sizeof(unsigned int);
    light->setnumChildren(childrenCount);

    // Light type
    unsigned char subtype;
    memcpy(&subtype, data + position, sizeof(unsigned char));
    position += sizeof(unsigned char);

    // Set the light type
    switch (static_cast<Light::LightType>(subtype)) {
    case Light::LightType::OMNI:
        light->setType(Light::LightType::OMNI, "omni");
        break;
    case Light::LightType::DIRECTIONAL:
        light->setType(Light::LightType::DIRECTIONAL, "directional");
        break;
    case Light::LightType::SPOT:
        light->setType(Light::LightType::SPOT, "spot");
        break;
    default:
        light->setType(Light::LightType::UNDEFINED, "UNDEFINED");
    }

    // Light color
    glm::vec3 color;
    memcpy(&color, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);
    light->setColor(color);

    // Attenuation (constant, linear, quadratic)
    glm::vec3 attenuation;
    memcpy(&attenuation, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);
    light->setAttenuation(attenuation);

    // Position (for point lights and spotlights)
    glm::vec3 positionVec;
    memcpy(&positionVec, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);
    light->setPosition(positionVec);

    // Light direction (for directional and spotlights)
    glm::vec3 direction;
    memcpy(&direction, data + position, sizeof(glm::vec3));
    position += sizeof(glm::vec3);
    light->setDirection(direction);

    // Cutoff (for spotlights)
    float cutoffAngle;
    memcpy(&cutoffAngle, data + position, sizeof(float));
    position += sizeof(float);
    light->setCutoff(cutoffAngle);

    return light;
}
