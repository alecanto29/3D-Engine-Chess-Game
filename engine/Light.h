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
        OMNI,
        SPOT, 
        UNDEFINED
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

    // Setters
    void setType(LightType type, const std::string& name);
    void setColor(const glm::vec3& color);
    void setDirection(const glm::vec3& direction);
    void setPosition(const glm::vec3& position);
    void setAttenuation(const glm::vec3& attenuation);
    void setCutoff(float cutoff);

    // Getters
    LightType getType() const;
    std::string getTypeName() const;
    glm::vec3 getColor() const;
    glm::vec3 getDirection() const;
    glm::vec3 getPosition() const;
    glm::vec3 getAttenuation() const;
    float getCutoff() const;


    // Metodi di applicazione
    void apply() const; // Configura la luce in OpenGL

    // Override del metodo render
    void render(const glm::mat4& finalMatrix) override;
};