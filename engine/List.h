#pragma once

#include "Object.h"
#include "Node.h"

// Librerie C++
#include <vector>
#include <string>
#include <iostream>

/**
 * Classe List: una collezione di puntatori a oggetti `Node`.
 * Eredita dalla classe base `Object`.
 */
class List : public Object {

public:

   List();

   // Render e Pass
   void render(const glm::mat4& finalMatrix);
   void pass(const glm::mat4& cameraMatrix, const glm::mat4& parentMatrix);

   /**
    * Aggiunge un elemento alla lista.
    * @param elementToAdd Puntatore al nodo da aggiungere.
    */
   void addElement(Node* elementToAdd);

   /**
    * Rimuove un elemento dalla lista in base al nome.
    * @param name Nome del nodo da rimuovere.
    */
   void removeElementByName(const std::string& name);

   /**
    * Rimuove un elemento dalla lista in base all'ID.
    * @param id ID del nodo da rimuovere.
    */
   void removeElementByID(int id);

   /**
    * Ottiene un elemento dalla lista in base all'ID.
    * @param id ID del nodo da cercare.
    * @return Puntatore al nodo trovato o nullptr se non esiste.
    */
   Node* getElementByID(int id);

private:
   /**
    * Lista di puntatori ai nodi.
    */
   std::vector<Node*> nodeList;
};
