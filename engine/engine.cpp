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
   
   // C/C++:
   #include <iostream>   
   #include <source_location>
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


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
 free();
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
bool ENG_API Eng::Base::init(int argc, char* argv[])
{
    // Inizializzazione del motore
    std::cout << "[engine initialized]" << std::endl;

    ///////////////////////
    // Inizializzazione FreeGLUT
    ///////////////////////
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("FreeGLUT Example - Engine Window");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    ///////////////////////
    // Configurazione OpenGL
    ///////////////////////
    glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, 800, 600);

    ///////////////////////
    // Creazione della scena
    ///////////////////////
    rootNode = new Node({}, nullptr, glm::mat4(1.0f));
    currentCamera = new Camera("MainCamera", rootNode, glm::mat4(1.0f));
    currentCamera->setPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);

    auto mesh = new Mesh("MeshNode", rootNode, glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -5.0f)));
    rootNode->addChild(mesh);
    mesh->setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -5.0f)));

    ///////////////////////
    // Callback di Rendering
    ///////////////////////
    glutDisplayFunc([]() {
        Eng::Base::getInstance().renderScene();
    });

    ///////////////////////
    // Avvia il loop principale di FreeGLUT
    ///////////////////////
    reserved->initFlag = true;
    glutMainLoop();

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

    if (rootNode)
    {
        delete rootNode;
        rootNode = nullptr;
    }

    currentCamera = nullptr;

    std::cout << "[engine deinitialized]" << std::endl;
    return true;
}

///////////////////////////////////////////////////////////////////////////////////////
/**
 * Render the scene.
 * @param cameraMatrix Camera transformation matrix
 */
void Eng::Base::renderScene()
{
    // Pulizia del buffer colore e del buffer profondità
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Passa attraverso il grafo della scena e renderizza
    if (currentCamera && rootNode) {
        rootNode->pass(currentCamera->getCameraMatrix(), glm::mat4(1.0f));
    }

    // Scambia i buffer per visualizzare il risultato
    glutSwapBuffers();
}




