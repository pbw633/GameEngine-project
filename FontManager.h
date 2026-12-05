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
	sf::Font& getFont(std::string fontName);
	std::vector< std::pair<std::string, sf::Font> >& getFontPairs();

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
	void loadFont(std::string fontName, std::string fileLocation);
	void removeFont(std::string fontName);
	bool containsFont(std::string fontName);
	void clear();
private:
	// ------------------- variables --------------------
	std::vector< std::pair<std::string, sf::Font> > fontPairs;

	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------
	std::pair<std::string, sf::Font>& getFontPairAtIndex(int index);

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
};

