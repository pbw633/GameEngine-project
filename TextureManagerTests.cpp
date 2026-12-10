#include "TextureManagerTests.h"
#include "TextureManager.h"
#include "TestSfmlErrors.h"
#include <stdexcept>
#include <vector>

void textureManagerInitialStateTest() {
	// Setup
	TextureManager manager;
	const bool expectedFound = false;
	const size_t expectedCount = 0;

	// Act
	bool returnedFound = manager.containsTexture("player");
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (returnedFound != expectedFound || returnedCount != expectedCount) {
		throw std::runtime_error("Texture manager should start empty");
	}
}

void textureManagerLoadTest() {
	// Setup
	TextureManager manager;
	const std::string playerPath = "Assets/TestAssets/player.png";
	const std::string menuPath = "Assets/TestAssets/menu.png";
	sf::Image playerImage;
	sf::Image menuImage;
	bool playerFixtureLoaded = playerImage.loadFromFile(playerPath);
	bool menuFixtureLoaded = menuImage.loadFromFile(menuPath);
	sf::Vector2u expectedPlayerSize = playerImage.getSize();
	sf::Vector2u expectedMenuSize = menuImage.getSize();

	// Act
	manager.loadTexture("player", playerPath);
	manager.loadTexture("menu", menuPath);
	sf::Vector2u returnedPlayerSize = manager.getTexture("player").getSize();
	sf::Vector2u returnedMenuSize = manager.getTexture("menu").getSize();

	// Assert
	if (!playerFixtureLoaded || !menuFixtureLoaded) {
		throw std::runtime_error("Could not load texture test fixtures");
	}
	if (returnedPlayerSize != expectedPlayerSize || returnedMenuSize != expectedMenuSize) {
		throw std::runtime_error("Texture manager returned the wrong textures");
	}
}

void textureManagerNamesTest() {
	// Setup
	TextureManager manager;
	const std::vector<std::string> expectedNames = { "player", "menu" };
	const size_t expectedCount = 2;
	const bool expectedFound = true;
	const bool expectedMissing = false;

	// Act
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	bool returnedPlayerFound = manager.containsTexture("player");
	bool returnedMenuFound = manager.containsTexture("menu");
	bool returnedMissing = manager.containsTexture("missing");
	size_t returnedCount = manager.getTexturePairs().size();
	std::vector<std::string> returnedNames;
	for (const auto& pair : manager.getTexturePairs()) {
		returnedNames.push_back(pair.first);
	}

	// Assert
	if (returnedPlayerFound != expectedFound || returnedMenuFound != expectedFound || returnedMissing != expectedMissing || returnedCount != expectedCount || returnedNames != expectedNames) {
		throw std::runtime_error("Texture manager did not store the expected names");
	}
}

void textureManagerLookupTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const sf::Texture* expectedAddress = &manager.getTexturePairs()[0].second;

	// Act
	const sf::Texture* returnedAddress = &manager.getTexture("player");

	// Assert
	if (returnedAddress != expectedAddress) {
		throw std::runtime_error("Texture lookup does not match stored pairs");
	}
}

void textureManagerRemoveTest() {
	// Setup
	TextureManager manager;
	sf::Image menuImage;
	bool menuFixtureLoaded = menuImage.loadFromFile("Assets/TestAssets/menu.png");
	sf::Vector2u expectedMenuSize = menuImage.getSize();
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const bool expectedPlayerFound = false;
	const bool expectedMenuFound = true;
	const size_t expectedCount = 1;

	// Act
	manager.unLoadTexture("player");
	bool returnedPlayerFound = manager.containsTexture("player");
	bool returnedMenuFound = manager.containsTexture("menu");
	size_t returnedCount = manager.getTexturePairs().size();
	sf::Vector2u returnedMenuSize = manager.getTexture("menu").getSize();

	// Assert
	if (!menuFixtureLoaded) {
		throw std::runtime_error("Could not load texture test fixture");
	}
	if (returnedPlayerFound != expectedPlayerFound || returnedMenuFound != expectedMenuFound || returnedCount != expectedCount || returnedMenuSize != expectedMenuSize) {
		throw std::runtime_error("Removing a texture did not preserve the other texture");
	}
}

void textureManagerClearTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const size_t expectedCount = 0;
	const bool expectedFound = false;

	// Act
	manager.clear();
	size_t returnedCount = manager.getTexturePairs().size();
	bool returnedFound = manager.containsTexture("menu");

	// Assert
	if (returnedCount != expectedCount || returnedFound != expectedFound) {
		throw std::runtime_error("Clearing textures did not empty the manager");
	}
}

void textureManagerEmptyErrorsTest() {
	// Setup
	TextureManager manager;
	const bool expectedException = true;
	const size_t expectedCount = 0;
	bool getThrew = false;
	bool removeThrew = false;
	const std::string missingPath = "Assets/TestAssets/missing-test-texture.png";

	// Act
	try { manager.getTexture("missing"); } catch (const std::runtime_error&) { getThrew = true; }
	try { manager.unLoadTexture("missing"); } catch (const std::runtime_error&) { removeThrew = true; }
	TestSfmlErrors::expectLoadFailure("Failed to load image \"" + missingPath + "\"", [&]() { manager.loadTexture("missing", missingPath); });
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (getThrew != expectedException || removeThrew != expectedException) {
		throw std::runtime_error("Texture manager did not reject an invalid empty-manager operation");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed texture load changed the manager");
	}
}

void textureManagerPopulatedErrorsTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const bool expectedException = true;
	const bool expectedFound = true;
	const size_t expectedCount = 1;
	bool duplicateThrew = false;
	bool getThrew = false;
	bool removeThrew = false;

	// Act
	try { manager.loadTexture("player", "Assets/TestAssets/menu.png"); } catch (const std::invalid_argument&) { duplicateThrew = true; }
	try { manager.getTexture("missing"); } catch (const std::invalid_argument&) { getThrew = true; }
	try { manager.unLoadTexture("missing"); } catch (const std::invalid_argument&) { removeThrew = true; }
	size_t returnedCount = manager.getTexturePairs().size();
	bool returnedFound = manager.containsTexture("player");

	// Assert
	if (duplicateThrew != expectedException || getThrew != expectedException || removeThrew != expectedException) {
		throw std::runtime_error("Texture manager did not reject an invalid populated-manager operation");
	}
	if (returnedCount != expectedCount || returnedFound != expectedFound) {
		throw std::runtime_error("Failed texture operation changed the manager");
	}
}
