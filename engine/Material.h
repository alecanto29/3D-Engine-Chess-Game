#pragma once

#include "Object.h"
#include "Texture.h"

//GLM
#include <glm/glm.hpp>


class Material : public Object {
public:

    // Costruttore
    Material(
       const glm::vec4& ambient,
       const glm::vec4& diffuse,
       const glm::vec4& specular,
       const glm::vec4& emissive,
       float shininessVal,
       Texture* tex
    );



    Material() = default;

    // Metodo per applicare il materiale
    void render(const glm::mat4& finalMatrix) override;

    Texture* getTex() const;

    void setTexID(unsigned int ID);

    // Getter e Setter per ambientColor
    const glm::vec4& getAmbientColor() const;
    void setAmbientColor(const glm::vec4& color);

    // Getter e Setter per diffuseColor
    const glm::vec4& getDiffuseColor() const;
    void setDiffuseColor(const glm::vec4& color);

    // Getter e Setter per specularColor
    const glm::vec4& getSpecularColor() const;
    void setSpecularColor(const glm::vec4& color);

    // Getter e Setter per emissiveColor
    const glm::vec4& getEmissiveColor() const;
    void setEmissiveColor(const glm::vec4& color);

    // Getter e Setter per shininess
    float getShininess() const;
    void setShininess(float shininessVal);

    // Getter e Setter per texture
    Texture* getTexture() const;
    void setTexture(Texture* tex);

    void setTexName(std::string& texName);

private:

   // Proprietà del materiale
   glm::vec4 ambientColor;  // Colore ambiente (RGBA)
   glm::vec4 diffuseColor;  // Colore diffuso (RGBA)
   glm::vec4 specularColor; // Colore speculare (RGBA)
   glm::vec4 emissiveColor; // Colore emissivo (RGBA)
   float shininess;         // Esponente di lucentezza
   Texture* texture;

};
