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

    // Mesh subtype
    unsigned char subtype;
    memcpy(&subtype, data + position, sizeof(unsigned char));
    position += sizeof(unsigned char);

    // Material name
    std::string materialName(data + position);
    position += static_cast<unsigned int>(materialName.length()) + 1;
    if (mesh->getMaterial() != nullptr) {
        mesh->getMaterial()->setName(materialName);
    }

    // Associate the corresponding material (if found)
    Material* associatedMaterial = nullptr;
    for (const auto& material : materials) {
        if (material->getName() == materialName) {
            associatedMaterial = material;
            break;
        }
    }
    mesh->setMaterial(associatedMaterial);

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
