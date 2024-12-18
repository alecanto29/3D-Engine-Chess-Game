/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
 */



//////////////
// #INCLUDE //
//////////////

   // Library header:
   #include "engine.h"

   // C/C++:
   #include <iostream>



//////////
// MAIN //
//////////

/**
 * Application entry point.
 * @param argc number of command-line arguments passed
 * @param argv array containing up to argc passed arguments
 * @return error code (0 on success, error code otherwise)
 */
int main(int argc, char *argv[])
{
   // Credits:
   std::cout << "Client application example, A. Peternier (C) SUPSI" << std::endl;
   std::cout << std::endl;

   Eng::MVsio &eng = Eng::MVsio::getInstance();

   // Init engine:
   eng.init(argc, argv);

   if (eng.load("C:/Users/franc/Desktop/cg_ovosdk/examples/prova.ovo")) { // se caricamento andato a buon fine -> render
	   eng.renderScene();
   }

   eng.swapAndLoop();

   // Release engine:
   eng.free();

   // Done:
   std::cout << "\n[application terminated]" << std::endl;
   return 0;
}
