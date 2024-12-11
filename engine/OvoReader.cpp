#include "ovoreader.h"
#include "keyValueStack.h"

// Declare vectors to store various objects in the scene
 std::vector<Material*> materials;
 std::vector<Node*> nodes;
 std::vector<Mesh*> meshes;
 std::vector<Light*> lights;

// Function to check if the command line parameters are correct
bool checkParamters(int argc, char* argv[]) {
	if (argc < 2 || argc > 3) {
		std::cout << "Render the content of an OVO file" << std::endl << std::endl;
		std::cout << "Syntax:" << std::endl;
		std::cout << "   ovoreader [filename.ovo]" << std::endl << std::endl;
		return false;
	}
	return true;
}

// Function to extract the path from a full file path
char* extractPath(const char* fullPath) {
	const char* lastSlash = strrchr(fullPath, '\\');
	if (!lastSlash) {
		lastSlash = strrchr(fullPath, '/');
	}
	if (!lastSlash) {
		char* pathCopy = new char[strlen(fullPath) + 1];
		strcpy(pathCopy, fullPath);
		return pathCopy;
	}
	else {
		size_t pathLength = lastSlash - fullPath + 1;
		char* pathOnly = new char[pathLength + 1];
		strncpy(pathOnly, fullPath, pathLength);
		pathOnly[pathLength] = '\0';
		return pathOnly;
	}
}


// Main function to read the OVO file
int reader(char* paramfile) {

	// Open the file for reading
	FILE* dat = fopen(paramfile, "rb");
	if (dat == nullptr) {
		std::cout << "ERROR: unable to open file '" << paramfile << "'" << std::endl;
		return 1;
	}

	// Extract the path for materials
	char* pathMaterial = extractPath(paramfile);

	KeyValueStack kvStack;  

	std::cout.precision(2);
	std::cout << std::fixed;

	unsigned int chunkId, chunkSize;
	while (true) {
		// Read chunk ID and size
		fread(&chunkId, sizeof(unsigned int), 1, dat);
		if (feof(dat)) break;
		fread(&chunkSize, sizeof(unsigned int), 1, dat);

		// Allocate memory for chunk data and read it
		char* data = new char[chunkSize];
		if (fread(data, sizeof(char), chunkSize, dat) != chunkSize) {
			std::cout << "ERROR: unable to read from file '" << paramfile << "'" << std::endl;
			fclose(dat);
			delete[] data;
			return 2;
		}

		unsigned int versionId;

		unsigned int position = 0;
		switch ((OvObject::Type)chunkId) {

		case OvObject::Type::OBJECT:
		{
			// Process an OBJECT chunk
			memcpy(&versionId, data + position, sizeof(unsigned int));
			position += sizeof(unsigned int);
		}
		break;

		case OvObject::Type::NODE:
		{
			// Process a NODE chunk
			Node* node = readNode(data, position);
			int key = kvStack.firstId();

			if (key > -1) {
				Node* parent = nodes[0]->findByID(key);
				node->setParent(parent);

				parent->addChild(node);
				kvStack.decrementValue(key);
			}

			if (node->getNumberOfChild() > 0) {
				kvStack.push(node->getID(), node->getNumberOfChild());
			}

			nodes.push_back(node);
		}
		break;

		case OvObject::Type::MATERIAL:
		{
			// Process a MATERIAL chunk
			Material* material = readMaterial(data, position);

			//Texture* texture = make_shared<Texture>();
			//texture->pathMaterial = pathMaterial;
			//texture->buildTexture(material->textureName);

			//material->texture = texture;
			materials.push_back(material);

		}
		break;

		case OvObject::Type::MESH:
		case OvObject::Type::SKINNED:
		{
			// Process a MESH or SKINNED chunk
			Mesh* mesh = readMesh(data, position, materials);
			int key = kvStack.firstId();
			if (key > -1) {
				
				Node* parent = nodes[0]->findByID(key);
				mesh->setParent(parent);
				parent->addChild(mesh);

				// mesh->setLocalMatrix(foundNode->getLocalMatrix() * mesh->getLocalMatrix()); teoricamente da rimuovere perchè lo facciamo già nel pass()
				
				kvStack.decrementValue(key);
			}
			if (mesh->getNumberOfChild() > 0) {
				kvStack.push(mesh->getID(), mesh->getNumberOfChild());
			}
			meshes.push_back(mesh);

		}
		break;

		case OvObject::Type::LIGHT:
{
    // Processa il chunk LIGHT
    Light* light = readLight(data, position);

    int key = kvStack.firstId();
    if (key > -1) {
   
        Node* parent = nodes[0]->findByID(key);
		light->setParent(parent);

        if (parent) {
			parent->addChild(light);

            //light->setLocalMatrix(foundNode->getLocalMatrix() * light->getLocalMatrix()); come sopra
        }
        kvStack.decrementValue(key);
    }

    if (light->getNumberOfChild() > 0) {
        kvStack.push(light->getID(), light->getNumberOfChild());
    }

    lights.push_back(light);

		}
		break;

		case OvObject::Type::BONE:
		{
			// Process a BONE chunk (currently not implemented)
		}
		break;

		default:
			// Handle unknown chunk types
			std::cout << "UNKNOWN]" << std::endl;
			std::cout << "ERROR: corrupted or bad data in file " << paramfile << std::endl;
			fclose(dat);
			delete[] data;
			return 3;
		}

		delete[] data;
	}

	fclose(dat);
	return 0;
}
