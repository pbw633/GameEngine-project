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
class FontManager
{
public:
	// ------------------- variables --------------------

	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------
	sf::Font& getFont(std::string fontname);

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
	void removeFont(std::string fontName);
	bool containsFont(std::string fontName);
	// void clear(); // might be neccesary to later to have a clear method
private:
	// ------------------- variables --------------------
	
	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
};

