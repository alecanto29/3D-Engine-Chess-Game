
#include "List.h"

//C++
#include <iostream>

List::List() {
   std::cout << "Lista creata. Nessun nodo iniziale." << std::endl;
}

#include <iostream>
#include "list.h" // Include della classe List e Node

// Metodo per stampare la gerarchia del grafo di scena
void List::printHierarchy() const {
    // Funzione ricorsiva per esplorare e stampare i nodi
    auto printNodeHierarchy = [](const Node* node, int depth, const auto& printRef) -> void {
        if (!node) return;

        // Stampa il nodo corrente con l'indentazione basata sulla profondità
        for (int i = 0; i < depth; ++i) std::cout << "    "; // Indentazione
        std::cout << "Nodo: " << node->getName()
            << ", Numero figli: " << node->getNumberOfChild();
        if (Node* parent = node->getParent()) {
            std::cout << ", Figlio di: " << parent->getName();
        }
        std::cout << std::endl;

        // Chiamata ricorsiva per i figli
        for (Node* child : node->getChildren()) {
            printRef(child, depth + 1, printRef);
        }
        };

    // Itera sui nodi e stampa solo quelli senza genitore
    for (const Node* node : nodeList) {
        if (!node->getParent()) {
            printNodeHierarchy(node, 0, printNodeHierarchy);
        }
    }
}


/*Il metodo pass aggiorna le matrici di tutti i nodi direttamente collegati
al nodo da cui viene chiamato. in questo modo le trasformazioni vengono applicate
a tutta la composizione*/
void List::pass(Node* root) {
   // Verifica se il nodo root è valido
   if (root == nullptr) return;

   // Ottieni la matrice del genitore, se esiste
   glm::mat4 parentWorldMatrix = root->getParent()
                               ? root->getParent()->getWorldMatrix()
                               : glm::mat4(1.0f);

   // Aggiorna la matrice del mondo del nodo corrente
   root->setWorldMatrix(parentWorldMatrix * root->getLocalMatrix());

   // Aggiungi il nodo corrente alla lista se non è una luce
   if (dynamic_cast<Light*>(root) == nullptr) {
       nodeList.push_back(root);
   }
   else {
       nodeList.push_front(root);
   }

   // Processa ricorsivamente i figli del nodo corrente
   for (Node* child : root->getChildren()) {
      if (child && !dynamic_cast<Camera*>(child)) { // Verifica che il puntatore sia valido
         pass(child); // Chiamata ricorsiva
      }
   }
}

void List::render(const glm::mat4& camera) {

   for (auto& node : nodeList) {
      if (node) {
          glm::mat4 finalMatrix = camera * node->getWorldMatrix();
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
