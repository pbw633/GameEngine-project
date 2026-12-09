#pragma once
#include <list>
#include <string>
#include <utility>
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
	// Loading or removing other fonts does not move a font. Removing it, clearing,
	// assigning to, or destroying the manager invalidates affected references.
	// SFML objects must stop using a font before it is invalidated.
	sf::Font& getFont(std::string fontName);
	const sf::Font& getFont(std::string fontName) const;
	const std::list< std::pair<std::string, sf::Font> >& getFontPairs() const;

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
	void loadFont(std::string fontName, std::string fileLocation);
	void loadFontFromRegistry(const std::string& fontName,
		const std::string& registryPath = "Assets/Registry/AssetRegistry.txt");
	void removeFont(std::string fontName);
	bool containsFont(std::string fontName) const;
	void clear();
private:
	// ------------------- variables --------------------
	std::list< std::pair<std::string, sf::Font> > fontPairs;

	// ------------------- Initilazation -----------------

	// ------------------- Setters ----------------------

	// ------------------- Getters ---------------------

	// ------------------- Adders ----------------------

	// ------------------- Actions ---------------------
};

