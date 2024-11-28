#include "List.h"

List::List() {
   std::cout << "Lista creata. Nessun nodo iniziale." << std::endl;
}

void List::pass(const glm::mat4& cameraMatrix, const glm::mat4& parentMatrix) {
   for (auto& node : nodeList) {
      if (node) {
         node->pass(cameraMatrix, parentMatrix); // Chiama il metodo pass del nodo
      }
   }
}

void List::render(const glm::mat4& finalMatrix) {
   for (auto& node : nodeList) {
      if (node) {
         std::cout << "ho trovato un %s" << node->getName() << " nella lista" << std::endl;
         node->render(finalMatrix * node->getWorldMatrix()); // Chiama il metodo render del nodo
      }
   }
}




// Aggiunge un elemento alla lista
void List::addElement(Node* elementToAdd) {
   nodeList.push_back(elementToAdd);
}

// Rimuove un elemento dalla lista in base al nome
void List::removeElementByName(const std::string& name) {
   for (auto it = nodeList.begin(); it != nodeList.end(); ++it) {
      if ((*it)->getName() == name) {  // Confronto corretto della stringa
         nodeList.erase(it);         // Rimuove l'elemento dall'iteratore
         return;                     // Esce dopo aver trovato e rimosso l'elemento
      }
   }
}

// Rimuove un elemento dalla lista in base all'ID
void List::removeElementByID(int id) {
   for (auto it = nodeList.begin(); it != nodeList.end(); ++it) {
      if ((*it)->getID() == id) {     // Confronto corretto dell'ID
         nodeList.erase(it);         // Rimuove l'elemento dall'iteratore
         return;                     // Esce dopo aver trovato e rimosso l'elemento
      }
   }
}

// Restituisce un elemento in base all'ID
Node* List::getElementByID(int id) {
   for (auto it = nodeList.begin(); it != nodeList.end(); ++it) {
      if ((*it)->getID() == id) {
         return *it;                 // Restituisce il puntatore al nodo trovato
      }
   }
   return nullptr;                     // Restituisce nullptr se l'elemento non è stato trovato
}
