#pragma once
#include <list>
#include <string>
#include <utility>
#include <SFML/Audio.hpp>

class SoundManager {
public:
	// Stop using a buffer before removing it, clearing, assigning, or destroying the manager.
	sf::SoundBuffer& getSound(const std::string& soundName);
	const sf::SoundBuffer& getSound(const std::string& soundName) const;
	const std::list<std::pair<std::string, sf::SoundBuffer>>& getSoundPairs() const;

	void loadSound(const std::string& soundName, const std::string& fileLocation);
	void loadSoundFromRegistry(const std::string& soundName,
		const std::string& registryPath = "Assets/Registry/AssetRegistry.txt");
	void removeSound(const std::string& soundName);
	bool containsSound(const std::string& soundName) const;
	void clear();

private:
	std::list<std::pair<std::string, sf::SoundBuffer>> soundPairs;
};
