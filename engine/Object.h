#pragma once

//GLM
#include <glm/glm.hpp>

//C++
#include <string>

class Object {
	unsigned int id;
	std::string name;

public:

	Object() = default;

	//costruttore e distruttore
	Object(std::string name);
	Object();
	virtual ~Object() = default;

	virtual void render(const glm::mat4& finalMatrix) = 0;

	// Genera ID univoci per ogni oggetto
	static unsigned int idGenerator();

	//getters e setters
	unsigned int getID() const;
	void setID(unsigned int id);

	std::string getName() const;
	void setName(std::string name);



};
