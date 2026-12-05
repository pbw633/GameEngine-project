#include "FontManager.h"
#include <stdexcept>

// ------------------- Getters ---------------------
sf::Font& FontManager::getFont(std::string fontName) {
	if (this->fontPairs.empty()) {
		throw std::runtime_error("FontManager::getFont:: No fonts loaded");
	}

	for (auto& fontPair : this->fontPairs) {
		if (fontPair.first == fontName) {
			return fontPair.second;
		}
	}

	throw std::invalid_argument("FontManager::getFont:: No font with specified name");
}

std::vector< std::pair<std::string, sf::Font> >& FontManager::getFontPairs() {
	return this->fontPairs;
}

// ------------------- Actions ---------------------
void FontManager::loadFont(std::string fontName, std::string fileLocation) {
	sf::Font font;
	if (!font.loadFromFile(fileLocation)) {
		throw std::runtime_error("FontManager::loadFont:: Could not load font from file");
	}

	if (this->containsFont(fontName)) {
		throw std::invalid_argument("FontManager::loadFont:: Font with specified name already exists");
	}

	this->fontPairs.push_back(std::make_pair(fontName, font));
}

bool FontManager::containsFont(std::string fontName) {
	for (const auto& fontPair : this->fontPairs) {
		if (fontPair.first == fontName) {
			return true;
		}
	}
	return false;
}

void FontManager::removeFont(std::string fontName) {
	if (this->fontPairs.empty()) {
		throw std::runtime_error("FontManager::removeFont:: No fonts loaded");
	}

	for (auto it = this->fontPairs.begin(); it != this->fontPairs.end(); ++it) {
		if (it->first == fontName) {
			this->fontPairs.erase(it);
			return;
		}
	}

	throw std::invalid_argument("FontManager::removeFont:: No font with specified name");
}

void FontManager::clear() {
	this->fontPairs.clear();
}

// ------------------- Private ---------------------

// ------------------- Getters ---------------------
std::pair<std::string, sf::Font>& FontManager::getFontPairAtIndex(int index) {
	if (this->fontPairs.empty()) {
		throw std::runtime_error("FontManager::getFontPairAtIndex:: No fonts loaded");
	}
	if (index < 0 || static_cast<std::vector< std::pair<std::string, sf::Font> >::size_type>(index) >= this->fontPairs.size()) {
		throw std::out_of_range("FontManager::getFontPairAtIndex:: Index out of range");
	}
	return this->fontPairs[index];
}
