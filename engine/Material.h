#pragma once

#include "Object.h"
#include "Texture.h"

//GLM
#include <glm/glm.hpp>


class Material : public Object {
public:
    // Proprietà del materiale

    glm::vec4 ambientColor;  // Colore ambiente (RGBA)
    glm::vec4 diffuseColor;  // Colore diffuso (RGBA)
    glm::vec4 specularColor; // Colore speculare (RGBA)
    glm::vec4 emissiveColor; // Colore emissivo (RGBA)
    float shininess;         // Esponente di lucentezza
    Texture* texture;

    // Costruttore
    Material(
       const glm::vec4& ambient,
       const glm::vec4& diffuse,
       const glm::vec4& specular,
       const glm::vec4& emissive,
       float shininessVal,
       Texture* tex
    );



    Material();

    // Metodo per applicare il materiale
    void render(const glm::mat4& finalMatrix) override;

    Texture* getTex() const;

    

    void setTexID(unsigned int ID);
};
