/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
 */



//////////////
// #INCLUDE //
//////////////

   // Main include:
    #include "engine.h"
    #include "Node.h"
    #include "Mesh.h"
    #include "Camera.h"
    #include <glm/glm.hpp>
    #include <glm/gtc/matrix_transform.hpp>
   
   // C/C++:
   #include <iostream>   
   #include <source_location>


/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern https://en.wikipedia.org/wiki/Opaque_pointer).
 */
struct Eng::Base::Reserved
{
   // Flags:
   bool initFlag;
   
   //Root of thea scene graph:
   Node* root;

   /**
    * Constructor.
    */
   Reserved() : initFlag{ false }, root(nullptr)
   {}
};



////////////////////////
// BODY OF CLASS Base //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor.
 */
ENG_API Eng::Base::Base() : reserved(std::make_unique<Eng::Base::Reserved>())
{  
#ifdef _DEBUG   
   std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor.
 */
ENG_API Eng::Base::~Base()
{
#ifdef _DEBUG
   std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Gets a reference to the (unique) singleton instance.
 * @return reference to singleton instance
 */
Eng::Base ENG_API &Eng::Base::getInstance()
{
   static Base instance;
   return instance;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Init internal components. 
 * @return TF
 */
bool ENG_API Eng::Base::init()
{
    // Inizializzazione del motore (già esistente):
    std::cout << "[engine initialized]" << std::endl;

    // Creare la scena:
        // Creare la scena:
    rootNode = new Node();        // Allocazione dinamica per il nodo radice
    auto mesh = new Mesh();       // Allocazione dinamica per la mesh
    currentCamera = new Camera(); // Allocazione dinamica per la camera

    // Configurare la camera:
    currentCamera->setPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);

    // Aggiungere il nodo della mesh alla scena:
    rootNode->addChild(mesh);
    mesh->setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -5.0f)));

}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool ENG_API Eng::Base::free()
{
    // Non inizializzato?
    if (!reserved->initFlag)
    {
        std::cout << "ERROR: engine not initialized" << std::endl;
        return false;
    }

    // Libera il grafo di scena
    if (reserved->root)
    {
        delete reserved->root;
        reserved->root = nullptr;
    }

    // Fatto:
    std::cout << "[<] Engine deinitialized" << std::endl;
    reserved->initFlag = false;
    return true;
}

///////////////////////////////////////////////////////////////////////////////////////
/**
 * Render the scene.
 * @param cameraMatrix Camera transformation matrix
 */
void Eng::Base::renderScene()
{
    if (!currentCamera || !rootNode)
    {
        std::cerr << "[error] Scene or camera not initialized!" << std::endl;
        return;
    }

    // Passare la matrice della camera al nodo radice:
    rootNode->pass(currentCamera->getCameraMatrix());
}

