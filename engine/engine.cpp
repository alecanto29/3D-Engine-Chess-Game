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

//FreeGLUT
#include <GL/freeglut.h>




/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern https://en.wikipedia.org/wiki/Opaque_pointer).
 */
struct Eng::MVsio::Reserved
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

// Constructor
ENG_API Eng::MVsio::MVsio() : reserved(std::make_unique<Eng::MVsio::Reserved>())
{  
#ifdef _DEBUG   
   std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}

// Destructor
ENG_API Eng::MVsio::~MVsio()
{
 free();
#ifdef _DEBUG
   std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


// Singleton instance
Eng::MVsio ENG_API &Eng::MVsio::getInstance()
{
   static MVsio instance;
   return instance;
}

////////////////////
// Main functions ///////////////////////////////////
////////////////////

bool ENG_API Eng::MVsio::init(int argc, char* argv[])
{
    std::cout << "[DEBUG] I'm inside init function" << std::endl;

    //inizializzazione FreeGlut
    initFreeGlut(argc, argv);

    // configurazione OpenGL
    initOpenGL();

    // Callback di Rendering
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);

    std::cout << "[DEBUG] I'm over the callback functions" << std::endl;

    return true;
}

bool Eng::MVsio::load(std::string path)
{
    Node* root = new Node({}, nullptr, glm::mat4(1.0f));
    rootNode = root;

    Camera* camera = new Camera("MainCamera", root, glm::mat4(1.0f));
    camera->setPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);
    currentCamera = camera;

    Texture* texture1 = new Texture("Texture1");

    texture1->createTexture();

    Material* cubeMaterial1 = new Material(
       glm::vec4(0.2f, 0.2f, 0.2f, 1.0f), // Colore ambientale
       glm::vec4(0.1f, 0.1f, 0.8f, 0.0f), // Colore diffuso
       glm::vec4(0.0f, 0.0f, 1.0f, 0.0f), // Colore speculare
       glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), // Emissione
       32.0f,                  // Lucentezza
       texture1
    );

    Material* cubeMaterial2 = new Material(
        glm::vec4(0.2f, 0.2f, 0.2f, 1.0f), // Colore ambientale
        glm::vec4(0.1f, 0.1f, 0.8f, 1.0f), // Colore diffuso
        glm::vec4(0.0f, 0.0f, 1.0f, 0.0f), // Colore speculare
        glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), // Emissione
        32.0f,                     // Lucentezza
       texture1
    );

    Material* cubeMaterial3 = new Material(
        glm::vec4(0.2f, 0.2f, 0.2f, 1.0f), // Colore ambientale
        glm::vec4(0.8f, 0.8f, 0.1f, 1.0f), // Colore diffuso (giallo)
        glm::vec4(1.0f, 1.0f, 0.0f, 0.0f), // Colore speculare
        glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), // Emissione
        32.0f,                             // Lucentezza
        texture1
    );

    Mesh* mesh = new Mesh("MeshNode", root, glm::mat4(1.0f), cubeMaterial1);
    mesh->setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -45.0f)));

    Mesh* mesh2 = new Mesh("secondoCubo", mesh, glm::mat4(1.0f), cubeMaterial1);
    mesh2->setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 5.0f, 45.0f)));

    Mesh* mesh3 = new Mesh("terzoCubo", mesh2, glm::mat4(1.0f), cubeMaterial1);
    mesh3->setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 45.0f)));

    Light* light = new Light("MainLight", root, 0);

    nodeList.pass(root);

    return true;
}

void Eng::MVsio::renderScene() {
    // Calcola le matrici di vista e proiezione della camera corrente
    if (currentCamera && rootNode) {
          glm::mat4 viewMatrix = currentCamera->getCameraMatrix();
          currentCamera->render(glm::mat4(1.0f)); // carica la matrice di proiezione su opengl

          nodeList.render(viewMatrix);
    }
}

bool Eng::MVsio::swapAndLoop() {
    // Scambia i buffer per visualizzare il risultato
    glutSwapBuffers();
    glutMainLoop();

    std::cout << "[DEBUG] I've set up the glut main loop function" << std::endl;

    return true;
}


bool ENG_API Eng::MVsio::free()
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

////////////
// OpenGL ////////////////////////////////
////////////

bool Eng::MVsio::initOpenGL()
{
    glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
    // Pulizia del buffer colore e profondità
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHT0);

    glViewport(0, 0, 800, 600);
     
    std::cout << "[DEBUG] I've configured the OpenGL context" << std::endl;

    return true;
}


//////////////
// FreeGlut //////////////////////////////
//////////////

bool Eng::MVsio::initFreeGlut(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    windowId = glutCreateWindow("FreeGLUT Example - Engine Window");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    std::cout << "[DEBUG] I've inizialized FreeGlut" << std::endl;

    return true;
}

///////////////
// Callbacks ///////////////////////////
///////////////

void Eng::MVsio::displayCallback() {
    // Ottieni l'istanza del singleton
    MVsio& engine = getInstance();

    // Pulisci i buffer colore e profondità
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Usa i metodi di istanza per il rendering
    if (engine.rootNode) {
        engine.renderScene();
    }

    glutSwapBuffers();
}

void Eng::MVsio::reshapeCallback(int width, int height) {
    // Ottieni l'istanza del singleton
    MVsio& engine = getInstance();

    if (height == 0) height = 1; // Evita divisioni per zero

    // Aggiorna il viewport
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);

    // Aggiorna la matrice di proiezione della camera
    if (engine.currentCamera) {
        // Calcola il nuovo rapporto d'aspetto
        float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        engine.currentCamera->setPerspective(45.0f, aspectRatio, 0.1f, 100.0f);
    }
    glMatrixMode(GL_MODELVIEW);

    // Forza un ridisegno dopo il ridimensionamento
    glutPostRedisplay();
}

void Eng::MVsio::keyboardCallback(unsigned char key, int mouseX, int mouseY) {
    MVsio& engine = getInstance();

    // Recupera il nodo del cubo (puoi usare un nome predefinito o direttamente il puntatore)
    static Node* cubeNode = Eng::MVsio::getInstance().rootNode->findByName("MeshNode");

    if (!cubeNode) {
        std::cerr << "Cube node not found!" << std::endl;
        return;
    }

    // Modifica della matrice del cubo
    glm::mat4 transform = cubeNode->getLocalMatrix();

    std::cout << "Key pressed: " << key << std::endl;

    switch (key) {
    case 'a': // Rotazione a sinistra
        transform = glm::rotate(transform, glm::radians(-5.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        break;
    case 'd': // Rotazione a destra
        transform = glm::rotate(transform, glm::radians(5.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        break;
    case 'w': // Rotazione verso l'alto
        transform = glm::rotate(transform, glm::radians(-5.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        break;
    case 's': // Rotazione verso il basso
        transform = glm::rotate(transform, glm::radians(5.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        break;
    default:
        return; // Nessuna azione per altri tasti
    }

    // Aggiorna la matrice locale del cubo
    cubeNode->setLocalMatrix(transform);

    // Forza il rendering di un nuovo frame
    glutPostWindowRedisplay(engine.windowId);
}
