#include "List.h"

List::List() {
   std::cout << "Lista creata. Nessun nodo iniziale." << std::endl;
}

/*Il metodo pass aggiorna le matrici di tutti i nodi direttamente collegati
al nodo da cui viene chiamato. in questo modo le trasformazioni vengono applicate
a tutta la composizione*/
void List::pass(Node* root) {
      
   // Verifica se il nodo root è valido
   if (root == nullptr) return;

   //aggiorno la matrice in world coordinates
   root->setWorldMatrix(root->getParent()->getWorldMatrix() * root->getLocalMatrix());

   // Aggiungi il nodo corrente alla lista se non è una luce
   /*
   if (dynamic_cast<Light*>(root) == nullptr) {
      nodeList.push_back(root);
   }
   else {
      nodeList.push_front(root);
   }

   */

   nodeList.push_back(root); //TEST

   // Scorri ricorsivamente i figli del nodo corrente
   for (Node* child : root->getChildren()) {
      pass(child);  // Chiamata ricorsiva per ciascun figlio
   }

 }


void List::render(glm::mat4 invMatrix) {

   for (auto& node : nodeList) {

      glm::mat4 finalMatrix = invMatrix * node->getWorldMatrix();

      if (node) {
         std::cout << "ho trovato un %s" << node->getName() << " nella lista" << std::endl;
         node->render(finalMatrix); // Chiama il metodo render del nodo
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
