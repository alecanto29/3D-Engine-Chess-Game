
#include <string>
#include <glm/glm.hpp>
#include "Object.h"



Object::Object(std::string name) 
	:name{name} {
	id = idGenerator();
}

unsigned int Object::getID() const {
	return id;
}

std::string Object::getName() const {
	return name;
}

void Object::setName(std::string setName) {
	name = setName;
}

unsigned int Object::idGenerator() {
	static unsigned int counter = NULL;
	if (counter == NULL) {
		counter = 0;
	}

	counter++;
	return counter;
}
