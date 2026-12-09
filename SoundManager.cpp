#include "SoundManager.h"
#include "AssetManager.h"
#include <stdexcept>

sf::SoundBuffer& SoundManager::getSound(const std::string& soundName) {
	for (auto& sound : soundPairs) {
		if (sound.first == soundName) return sound.second;
	}
	throw std::invalid_argument("SoundManager::getSound:: No sound with specified name: " + soundName);
}

const sf::SoundBuffer& SoundManager::getSound(const std::string& soundName) const {
	for (const auto& sound : soundPairs) {
		if (sound.first == soundName) return sound.second;
	}
	throw std::invalid_argument("SoundManager::getSound:: No sound with specified name: " + soundName);
}

const std::list<std::pair<std::string, sf::SoundBuffer>>& SoundManager::getSoundPairs() const {
	return soundPairs;
}

void SoundManager::loadSound(const std::string& soundName, const std::string& fileLocation) {
	if (soundName.empty()) throw std::invalid_argument("SoundManager::loadSound:: Sound name cannot be empty");
	if (containsSound(soundName)) throw std::invalid_argument("SoundManager::loadSound:: Sound already exists: " + soundName);
	sf::SoundBuffer buffer;
	if (!buffer.loadFromFile(fileLocation)) throw std::runtime_error("SoundManager::loadSound:: Could not load: " + fileLocation);
	soundPairs.emplace_back(soundName, buffer);
}

void SoundManager::loadSoundFromRegistry(const std::string& soundName, const std::string& registryPath) {
	loadSound(soundName, AssetManager::getAssetPath(registryPath, "sounds", soundName));
}

bool SoundManager::containsSound(const std::string& soundName) const {
	for (const auto& sound : soundPairs) {
		if (sound.first == soundName) return true;
	}
	return false;
}

void SoundManager::removeSound(const std::string& soundName) {
	for (auto it = soundPairs.begin(); it != soundPairs.end(); ++it) {
		if (it->first == soundName) {
			soundPairs.erase(it);
			return;
		}
	}
	throw std::invalid_argument("SoundManager::removeSound:: No sound with specified name: " + soundName);
}

void SoundManager::clear() {
	soundPairs.clear();
}
