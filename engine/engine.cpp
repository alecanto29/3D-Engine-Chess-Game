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
    // Already initialized?
    if (reserved->initFlag)
    {
        std::cout << "ERROR: engine already initialized" << std::endl;
        return false;
    }

    // Initialize scene graph root:
    reserved->root = new Node();

    // Done:
    std::cout << "[>] Engine initialized" << std::endl;
    reserved->initFlag = true;
    return true;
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
void Eng::Base::renderScene(const glm::mat4& cameraMatrix)
{
    if (!reserved->root)
    {
        std::cout << "ERROR: Scene graph root not initialized" << std::endl;
        return;
    }

    std::cout << "[>] Rendering scene..." << std::endl;
    reserved->root->pass(glm::mat4(1.0f), cameraMatrix);
}

