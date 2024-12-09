
#include "Material.h"

//FreeGLUT
#include <GL/freeglut.h>

// Costruttore
Material::Material(
    
    const glm::vec4& ambient,
    const glm::vec4& diffuse,
    const glm::vec4& specular,
    const glm::vec4& emissive,
    float shininessVal,
    Texture* tex)
    :
    ambientColor(ambient),
    diffuseColor(diffuse),
    specularColor(specular),
    emissiveColor(emissive),
    shininess(shininessVal),
    texture(tex) {}

Texture* Material::getTex() const {
   return texture;
}


// Metodo per applicare il materiale
void Material::render(const glm::mat4& finalMatrix){

    glMatrixMode(GL_MODELVIEW);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, &ambientColor[0]);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, &diffuseColor[0]);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, &specularColor[0]);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, &emissiveColor[0]);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);

    if (texture) {
       texture->render(glm::mat4(0.1f));
    }
    else {
       glDisable(GL_TEXTURE_2D);
    }
    
}
