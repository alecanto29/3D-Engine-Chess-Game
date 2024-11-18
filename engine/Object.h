#pragma once

#include <string>
#include <glm/glm.hpp>

class Object {
	unsigned int id;
	std::string name;

public:

	Object() = default;

	// nel costruttore incrementa 
	Object(std::string name);
	virtual ~Object() = default;
	virtual void render(glm::mat4 modelView) = 0;

	// per percorrere il grafico di scena e ritornare il primo oggetto che corrisponde a quell'id
	unsigned int getID() const;

	std::string getName() const;
	void setName(std::string name);

	// Genera ID univoci per ogni oggetto
	static unsigned int idGenerator(); 
};
