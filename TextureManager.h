#pragma once
#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
// This is used as a way to get textures so less copies of a texture does not have to be saved across classes and objects
// Later we need to see if no one uses texture then remove it
class TextureManager
{
public:
	// ------------------- variables --------------------

	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------
	sf::Texture& getTexture(std::string textureName);
	std::vector< std::pair<std::string, sf::Texture> >& getTexturePairs();
	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
	void loadTexture(std::string textureName, std::string fileLocation);
	void loadTextureFromRegistry(const std::string& textureName,
		const std::string& registryPath = "Assets/Registry/AssetRegistry.txt");

	void unLoadTexture(std::string textureName);
	bool containsTexture(std::string textureName);
	void clear(); 
private:
	// ------------------- variables --------------------
	std::vector< std::pair<std::string, sf::Texture> > texturePairs;
	
	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------
	std::pair<std::string, sf::Texture>& getTexturePairAtIndex(int index);

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
};

