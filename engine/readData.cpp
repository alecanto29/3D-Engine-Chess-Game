
#include "readData.h"

Node* readNode(char* data, unsigned int position) {
   Node* node = new Node();

   // Node name:
   char nodeName[FILENAME_MAX];
   strcpy(nodeName, data + position);
   position += (unsigned int)strlen(nodeName) + 1;
   node->setName(nodeName);

   // Node matrix:
   glm::mat4 matrix;
   memcpy(&matrix, data + position, sizeof(glm::mat4));
   position += sizeof(glm::mat4);
   node->setLocalMatrix(matrix);

   // Nr. of children nodes:
   unsigned int children;
   memcpy(&children, data + position, sizeof(unsigned int));
   position += sizeof(unsigned int);
   
   // Aggiunta nodi figli come placeholder (saranno letti in seguito)
   for (unsigned int i = 0; i < children; ++i) {
      node->addChild(nullptr); // Placeholder per il momento.
   }


   return node;
}


Material* readMaterial(char* data, unsigned int position) {
   Material* material = new Material();

   // Material name:
   char materialName[FILENAME_MAX];
   strcpy(materialName, data + position);
   position += (unsigned int)strlen(materialName) + 1;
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
   char textureName[FILENAME_MAX];
   strcpy(textureName, data + position);
   position += (unsigned int)strlen(textureName) + 1;
   std::string textureNameStr(textureName); // Conversione a std::string
   if (material->getTexture() != nullptr) {
      material->getTexture()->setName(textureNameStr);
   }

   material->setAmbientColor(albedo * 0.2f);
   material->setDiffuseColor(albedo * 0.6f);
   material->setSpecularColor(albedo * 0.4f);
   material->setShininess((1 - sqrt(roughness)) * 128);

   // Normal map filename, or [none] if not used:
   char normalMapName[FILENAME_MAX];
   strcpy(normalMapName, data + position);
   position += (unsigned int)strlen(normalMapName) + 1;

   // Height map filename, or [none] if not used:
   char heightMapName[FILENAME_MAX];
   strcpy(heightMapName, data + position);
   position += (unsigned int)strlen(heightMapName) + 1;

   // Roughness map filename, or [none] if not used:
   char roughnessMapName[FILENAME_MAX];
   strcpy(roughnessMapName, data + position);
   position += (unsigned int)strlen(roughnessMapName) + 1;

   // Metalness map filename, or [none] if not used:
   char metalnessMapName[FILENAME_MAX];
   strcpy(metalnessMapName, data + position);
   position += (unsigned int)strlen(metalnessMapName) + 1;

   return material;
}



Mesh* readMesh(char* data, unsigned int& position, const std::vector<Material*>& materials) {
   // Leggi il nome della mesh
   char meshName[FILENAME_MAX];
   strcpy(meshName, data + position);
   position += static_cast<unsigned int>(strlen(meshName)) + 1;

   // Leggi la matrice locale
   glm::mat4 localMatrix;
   memcpy(&localMatrix, data + position, sizeof(glm::mat4));
   position += sizeof(glm::mat4);

   // Crea una nuova mesh con nome e matrice locale
   Mesh* mesh = new Mesh(meshName, nullptr, localMatrix, nullptr);

   // Numero di nodi figli (puoi ignorare per ora se non necessario)
   unsigned int childrenCount;
   memcpy(&childrenCount, data + position, sizeof(unsigned int));
   position += sizeof(unsigned int);
   mesh->setnumChild(childrenCount);

   // Tipo di sottotipo della mesh
   unsigned char subtype;
   memcpy(&subtype, data + position, sizeof(unsigned char));
   position += sizeof(unsigned char);

   // Nome del materiale
   char materialName[FILENAME_MAX];
   strcpy(materialName, data + position);
   position += static_cast<unsigned int>(strlen(materialName)) + 1;
   mesh->getMaterial()->setName(materialName);

   // Associa il materiale corrispondente (se trovato)
   Material* associatedMaterial = nullptr;
   for (const auto& material : materials) {
      if (material->getName() == materialName) { // Supponendo un metodo getName nella classe Material
         associatedMaterial = material;
         break;
      }
   }
   mesh->setMaterial(associatedMaterial);

   return mesh;
}


Light* readLight(char* data, unsigned int& position) {
   // Leggi il nome della luce
   char lightName[FILENAME_MAX];
   strcpy(lightName, data + position);
   position += static_cast<unsigned int>(strlen(lightName)) + 1;

   // Matrice della luce
   glm::mat4 matrix;
   memcpy(&matrix, data + position, sizeof(glm::mat4));
   position += sizeof(glm::mat4);

   // Crea un nuovo oggetto Light con nome e matrice
   Light* light = new Light(lightName, nullptr, 0); // Passiamo `nullptr` come parent e `0` come ID inizialmente
   light->setLocalMatrix(matrix);

   // Numero di nodi figli
   unsigned int childrenCount;
   memcpy(&childrenCount, data + position, sizeof(unsigned int));
   position += sizeof(unsigned int);

   // Tipo di luce
   unsigned char subtype;
   memcpy(&subtype, data + position, sizeof(unsigned char));
   position += sizeof(unsigned char);

   // Imposta il sottotipo della luce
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

   // Colore della luce
   glm::vec3 color;
   memcpy(&color, data + position, sizeof(glm::vec3));
   position += sizeof(glm::vec3);
   light->setColor(color);

   // Attenuazione (costante, lineare, quadratica)
   glm::vec3 attenuation;
   memcpy(&attenuation, data + position, sizeof(glm::vec3));
   position += sizeof(glm::vec3);
   light->setAttenuation(attenuation);

   // Posizione (per luci puntiformi e spot)
   glm::vec3 positionVec;
   memcpy(&positionVec, data + position, sizeof(glm::vec3));
   position += sizeof(glm::vec3);
   light->setPosition(positionVec);

   // Direzione della luce (per direzionali e spot)
   glm::vec3 direction;
   memcpy(&direction, data + position, sizeof(glm::vec3));
   position += sizeof(glm::vec3);
   light->setDirection(direction);

   // Cutoff (per spotlight)
   float cutoffAngle;
   memcpy(&cutoffAngle, data + position, sizeof(float));
   position += sizeof(float);
   light->setCutoff(cutoffAngle);

   return light;
}
