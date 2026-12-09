#include "FontManager.h"
#include "AssetManager.h"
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

const sf::Font& FontManager::getFont(std::string fontName) const {
	if (this->fontPairs.empty()) {
		throw std::runtime_error("FontManager::getFont:: No fonts loaded");
	}

	for (const auto& fontPair : this->fontPairs) {
		if (fontPair.first == fontName) {
			return fontPair.second;
		}
	}

	throw std::invalid_argument("FontManager::getFont:: No font with specified name");
}

const std::list< std::pair<std::string, sf::Font> >& FontManager::getFontPairs() const {
	return this->fontPairs;
}

// ------------------- Actions ---------------------
void FontManager::loadFont(std::string fontName, std::string fileLocation) {
	if (fontName.empty()) {
		throw std::invalid_argument("FontManager::loadFont:: Font name cannot be empty");
	}
	if (this->containsFont(fontName)) {
		throw std::invalid_argument("FontManager::loadFont:: Font with specified name already exists");
	}

	sf::Font font;
	if (!font.loadFromFile(fileLocation)) {
		throw std::runtime_error("FontManager::loadFont:: Could not load font from file");
	}

	this->fontPairs.emplace_back(fontName, font);
}

void FontManager::loadFontFromRegistry(const std::string& fontName, const std::string& registryPath) {
	loadFont(fontName, AssetManager::getAssetPath(registryPath, "fonts", fontName));
}

bool FontManager::containsFont(std::string fontName) const {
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
