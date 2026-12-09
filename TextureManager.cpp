#include "TextureManager.h"
#include "AssetManager.h"

// ------------------- Initilazation -----------------

// ------------------- Setters ----------------------

// ------------------- Getters ---------------------
sf::Texture& TextureManager::getTexture(std::string textureName) {
	int numOfTextures = this->texturePairs.size();
	if (0 < numOfTextures) {
		for (int i = 0; i < numOfTextures; i++ ) {
			if (this->texturePairs[i].first == textureName) {
				return this->texturePairs[i].second;
			}
		}
	} else {
		throw std::runtime_error("TextureManager::getTexture:: No textures loaded");
	}
	
	throw std::invalid_argument("TextureManager::getTexture:: No texture with specified name");
}

std::vector< std::pair<std::string, sf::Texture> >& TextureManager::getTexturePairs() {
	return this->texturePairs;
}



// ------------------- Adders ----------------------

// ------------------- Actions ---------------------
void TextureManager::loadTexture(std::string textureName, std::string fileLocation) {
	sf::Texture texture;
	if (!texture.loadFromFile(fileLocation)) {
		throw std::runtime_error("TextureManager::loadTexture:: Could not load texture from file");
	}
	int numOfTextures = this->texturePairs.size();
	
	if (this->containsTexture(textureName)) {
		throw std::invalid_argument("TextureManager::loadTexture:: Texture with specified name already exists");
	}
	
	this->texturePairs.push_back(std::make_pair(textureName, texture));
}

void TextureManager::loadTextureFromRegistry(const std::string& textureName, const std::string& registryPath) {
	loadTexture(textureName, AssetManager::getAssetPath(registryPath, "textures", textureName));
}

bool TextureManager::containsTexture(std::string textureName) {
	int numOfTextures = this->texturePairs.size();
	if (0 < numOfTextures) {
		for (int i = 0; i < numOfTextures; i++) {
			if (this->texturePairs[i].first == textureName) {
				return true;
			}
		}
	} else {
		return false;
	}
	return false;
}

void TextureManager::unLoadTexture(std::string textureName) {
	int numOfTextures = this->texturePairs.size();
	if (0 < numOfTextures) {
		for (int i = 0; i < numOfTextures; i++) {
			if (this->texturePairs[i].first == textureName) {
				this->texturePairs.erase(this->texturePairs.begin() + i);
				return;
			}
		}
	} else {
		throw std::runtime_error("TextureManager::unLoadTexture:: No textures loaded");
	}
	throw std::invalid_argument("TextureManager::unLoadTexture:: No texture with specified name");
}

void TextureManager::clear() {
	this->texturePairs.clear();
}


// ------------------- Private ---------------------

// ------------------- Getters ---------------------
std::pair<std::string, sf::Texture>& TextureManager::getTexturePairAtIndex(int index) {
	int numOfTextures = this->texturePairs.size();
	if (0 < numOfTextures) {
		if (index < numOfTextures) {
			return this->texturePairs[index];
		} else {
			throw std::out_of_range("TextureManager::getTexturePairAtIndex:: Index out of range");
		}
	} else {
		throw std::runtime_error("TextureManager::getTexturePairAtIndex:: No textures loaded");
	}
}