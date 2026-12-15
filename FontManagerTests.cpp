#include "FontManagerTests.h"
#include "FontManager.h"
#include "TestSfmlErrors.h"
#include <stdexcept>
#include <vector>

void fontManagerInitialStateTest() {
	// Setup
	FontManager manager;
	const bool expectedContainsFont = false;
	const size_t expectedCount = 0;

	// Act
	bool returnedContainsFont = manager.containsFont("debug");
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedContainsFont != expectedContainsFont || returnedCount != expectedCount) {
		throw std::runtime_error("Font manager should start empty");
	}
}

void fontManagerLoadTest() {
	// Setup
	FontManager manager;
	const std::string debugPath = "Assets/TestAssets/arial.ttf";
	sf::Font debugFixture;
	bool debugFixtureLoaded = debugFixture.loadFromFile(debugPath);
	const std::string expectedDebugFamily = debugFixture.getInfo().family;

	// Act
	manager.loadFont("debug", debugPath);
	std::string returnedDebugFamily = manager.getFont("debug").getInfo().family;

	// Assert
	if (!debugFixtureLoaded) {
		throw std::runtime_error("Font fixture could not be loaded");
	}
	if (returnedDebugFamily != expectedDebugFamily) {
		throw std::runtime_error("Font manager returned the wrong font");
	}
}

void fontManagerContainsTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const FontManager& constManager = manager;
	const bool expectedFound = true;
	const bool expectedMissing = false;

	// Act
	bool returnedFound = constManager.containsFont("debug");
	bool returnedMissing = manager.containsFont("missing");

	// Assert
	if (returnedFound != expectedFound) {
		throw std::runtime_error("Font manager did not find a loaded font");
	}
	if (returnedMissing != expectedMissing) {
		throw std::runtime_error("Font manager found a font that was never loaded");
	}
}

void fontManagerNamesTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	const std::vector<std::string> expectedNames = { "debug", "ui" };

	// Act
	std::vector<std::string> returnedNames;
	for (const auto& pair : manager.getFontPairs()) {
		returnedNames.push_back(pair.first);
	}

	// Assert
	if (returnedNames != expectedNames) {
		throw std::runtime_error("Font manager did not store the expected names");
	}
}

void fontManagerReferenceTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	sf::Text debugText;
	debugText.setFont(manager.getFont("debug"));
	const sf::Font* expectedAddress = debugText.getFont();

	// Act
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	const FontManager& constManager = manager;
	const sf::Font* returnedAddress = &manager.getFont("debug");
	const sf::Font* returnedConstAddress = &constManager.getFont("debug");
	const sf::Font* returnedTextAddress = debugText.getFont();
	const sf::Font* returnedPairAddress = &manager.getFontPairs().front().second;

	// Assert
	if (returnedAddress != expectedAddress || returnedTextAddress != expectedAddress || returnedPairAddress != expectedAddress || returnedConstAddress != expectedAddress) {
		throw std::runtime_error("Font references were not preserved");
	}
}

void fontManagerRemoveTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	const bool expectedDebugFound = false;
	const size_t expectedCount = 1;

	// Act
	manager.removeFont("debug");
	bool returnedDebugFound = manager.containsFont("debug");
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedDebugFound != expectedDebugFound) {
		throw std::runtime_error("Removed font is still in the manager");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Removing a font left the wrong number of fonts");
	}
}

void fontManagerRemoveKeepsOtherTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	sf::Text uiText;
	uiText.setFont(manager.getFont("ui"));
	const sf::Font* expectedAddress = uiText.getFont();
	const std::string expectedFamily = manager.getFont("ui").getInfo().family;
	const bool expectedUiFound = true;

	// Act
	manager.removeFont("debug");
	bool returnedUiFound = manager.containsFont("ui");
	std::string returnedFamily = manager.getFont("ui").getInfo().family;
	const sf::Font* returnedAddress = &manager.getFont("ui");

	// Assert
	if (returnedUiFound != expectedUiFound) {
		throw std::runtime_error("Removing a font removed the other font");
	}
	if (returnedFamily != expectedFamily) {
		throw std::runtime_error("Removing a font changed the other font");
	}
	if (returnedAddress != expectedAddress) {
		throw std::runtime_error("Removing a font moved the other font in memory");
	}
}

void fontManagerClearTest() {
	// Setup
	FontManager manager;
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	const size_t expectedCount = 0;
	const bool expectedFound = false;

	// Act
	manager.clear();
	size_t returnedCount = manager.getFontPairs().size();
	bool returnedFound = manager.containsFont("ui");

	// Assert
	if (returnedCount != expectedCount || returnedFound != expectedFound) {
		throw std::runtime_error("Clearing fonts did not empty the manager");
	}
}

void fontManagerGetMissingOnEmptyManagerTest() {
	// Setup
	FontManager manager;
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { manager.getFont("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a font from an empty manager should throw");
	}
}

void fontManagerRemoveMissingOnEmptyManagerTest() {
	// Setup
	FontManager manager;
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { manager.removeFont("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Removing a font from an empty manager should throw");
	}
}

void fontManagerEmptyNameTest() {
	// Setup
	FontManager manager;
	const bool expectedException = true;
	const size_t expectedCount = 0;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadFont("", "Assets/TestAssets/arial.ttf"); });
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a font with an empty name should throw");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Loading a font with an empty name changed the manager");
	}
}

void fontManagerFailedLoadKeepsManagerEmptyTest() {
	// Setup
	FontManager manager;
	const std::string missingPath = "Assets/TestAssets/missing-test-font.ttf";
	const size_t expectedCount = 0;

	// Act
	TestSfmlErrors::expectLoadFailure("Failed to load font \"" + missingPath + "\"", [&]() { manager.loadFont("missing", missingPath); });
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed font load changed the manager");
	}
}

void fontManagerDuplicateLoadTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadFont("debug", "Assets/TestAssets/alagard.ttf"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a duplicate font name should throw");
	}
}

void fontManagerDuplicateLoadWithMissingFileTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadFont("debug", "Assets/TestAssets/missing-test-font.ttf"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a duplicate font name with a missing file should throw");
	}
}

void fontManagerDuplicateLoadKeepsOriginalTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const sf::Font* expectedAddress = &manager.getFont("debug");
	const size_t expectedCount = 1;

	// Act
	TestExceptions::throwsException<std::invalid_argument>([&]() { manager.loadFont("debug", "Assets/TestAssets/alagard.ttf"); });
	const sf::Font* returnedAddress = &manager.getFont("debug");
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedAddress != expectedAddress) {
		throw std::runtime_error("Duplicate load replaced the original font");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Duplicate load changed the number of fonts");
	}
}

void fontManagerGetMissingTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.getFont("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a missing font should throw");
	}
}

void fontManagerConstGetMissingTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const FontManager& constManager = manager;
	const bool expectedException = true;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { constManager.getFont("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a missing font from a const manager should throw");
	}
}

void fontManagerRemoveMissingTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const bool expectedException = true;
	const size_t expectedCount = 1;

	// Act
	bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { manager.removeFont("missing"); });
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Removing a missing font should throw");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Removing a missing font changed the manager");
	}
}
