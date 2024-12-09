#pragma once

#include "Node.h"

//GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

//C++
#include <string.h>


struct Light : public Node {
public:
    // Tipi di luce supportati
    enum class LightType {
        DIRECTIONAL,
        POINT,
        SPOT
    };

private:
    LightType type;         // Tipo di luce
    glm::vec3 color;        // Colore della luce (RGB)
    glm::vec3 direction;    // Direzione (per luci direzionali e spot)
    glm::vec3 position;     // Posizione (per luci puntiformi e spot)
    glm::vec3 attenuation;  // Attenuazione (costante, lineare, quadratica)
    float cutoffAngle;      // Angolo di cutoff (per luci spot)

    int lightId;         // Indice della luce in OpenGL (GL_LIGHT0, GL_LIGHT1, ...)


public:
    // Costruttore
    Light(const std::string& name, Node* parent, int id);

    virtual ~Light() = default;


    // Metodi di applicazione
    void apply() const; // Configura la luce in OpenGL

    // Override del metodo render
    void render(const glm::mat4& finalMatrix) override;
};