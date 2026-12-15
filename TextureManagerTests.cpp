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
	sf::Image playerImage;
	bool playerFixtureLoaded = playerImage.loadFromFile(playerPath);
	sf::Vector2u expectedPlayerSize = playerImage.getSize();

	// Act
	manager.loadTexture("player", playerPath);
	sf::Vector2u returnedPlayerSize = manager.getTexture("player").getSize();

	// Assert
	if (!playerFixtureLoaded) {
		throw std::runtime_error("Could not load texture test fixture");
	}
	if (returnedPlayerSize != expectedPlayerSize) {
		throw std::runtime_error("Texture manager returned the wrong texture");
	}
}

void textureManagerContainsTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const bool expectedFound = true;
	const bool expectedMissing = false;

	// Act
	bool returnedFound = manager.containsTexture("player");
	bool returnedMissing = manager.containsTexture("missing");

	// Assert
	if (returnedFound != expectedFound) {
		throw std::runtime_error("Texture manager did not find a loaded texture");
	}
	if (returnedMissing != expectedMissing) {
		throw std::runtime_error("Texture manager found a texture that was never loaded");
	}
}

void textureManagerNamesTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const std::vector<std::string> expectedNames = { "player", "menu" };

	// Act
	std::vector<std::string> returnedNames;
	for (const auto& pair : manager.getTexturePairs()) {
		returnedNames.push_back(pair.first);
	}

	// Assert
	if (returnedNames != expectedNames) {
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
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const bool expectedPlayerFound = false;
	const size_t expectedCount = 1;

	// Act
	manager.unLoadTexture("player");
	bool returnedPlayerFound = manager.containsTexture("player");
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (returnedPlayerFound != expectedPlayerFound) {
		throw std::runtime_error("Removed texture is still in the manager");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Removing a texture left the wrong number of textures");
	}
}

void textureManagerRemoveKeepsOtherTest() {
	// Setup
	TextureManager manager;
	sf::Image menuImage;
	bool menuFixtureLoaded = menuImage.loadFromFile("Assets/TestAssets/menu.png");
	sf::Vector2u expectedMenuSize = menuImage.getSize();
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	manager.loadTexture("menu", "Assets/TestAssets/menu.png");
	const bool expectedMenuFound = true;

	// Act
	manager.unLoadTexture("player");
	bool returnedMenuFound = manager.containsTexture("menu");
	sf::Vector2u returnedMenuSize = manager.getTexture("menu").getSize();

	// Assert
	if (!menuFixtureLoaded) {
		throw std::runtime_error("Could not load texture test fixture");
	}
	if (returnedMenuFound != expectedMenuFound) {
		throw std::runtime_error("Removing a texture removed the other texture");
	}
	if (returnedMenuSize != expectedMenuSize) {
		throw std::runtime_error("Removing a texture changed the other texture");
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

void textureManagerGetMissingOnEmptyManagerTest() {
	// Setup
	TextureManager manager;
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { manager.getTexture("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a texture from an empty manager should throw");
	}
}

void textureManagerRemoveMissingOnEmptyManagerTest() {
	// Setup
	TextureManager manager;
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { manager.unLoadTexture("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Removing a texture from an empty manager should throw");
	}
}

void textureManagerFailedLoadKeepsManagerEmptyTest() {
	// Setup
	TextureManager manager;
	const std::string missingPath = "Assets/TestAssets/missing-test-texture.png";
	const size_t expectedCount = 0;

	// Act
	TestSfmlErrors::expectLoadFailure("Failed to load image \"" + missingPath + "\"", [&]() { manager.loadTexture("missing", missingPath); });
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed texture load changed the manager");
	}
}

void textureManagerDuplicateLoadTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadTexture("player", "Assets/TestAssets/menu.png"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a duplicate texture name should throw");
	}
}

void textureManagerDuplicateLoadKeepsOriginalTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const sf::Texture* expectedAddress = &manager.getTexture("player");
	const size_t expectedCount = 1;

	// Act
	TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadTexture("player", "Assets/TestAssets/menu.png"); });
	const sf::Texture* returnedAddress = &manager.getTexture("player");
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (returnedAddress != expectedAddress) {
		throw std::runtime_error("Duplicate load replaced the original texture");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Duplicate load changed the number of textures");
	}
}

void textureManagerGetMissingTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.getTexture("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a missing texture should throw");
	}
}

void textureManagerRemoveMissingTest() {
	// Setup
	TextureManager manager;
	manager.loadTexture("player", "Assets/TestAssets/player.png");
	const bool expectedException = true;
	const size_t expectedCount = 1;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.unLoadTexture("missing"); });
	size_t returnedCount = manager.getTexturePairs().size();

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Removing a missing texture should throw");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Removing a missing texture changed the manager");
	}
}
