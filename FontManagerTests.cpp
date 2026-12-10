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
	const std::string uiPath = "Assets/TestAssets/alagard.ttf";
	sf::Font debugFixture;
	sf::Font uiFixture;
	bool debugFixtureLoaded = debugFixture.loadFromFile(debugPath);
	bool uiFixtureLoaded = uiFixture.loadFromFile(uiPath);
	const std::string expectedDebugFamily = debugFixture.getInfo().family;
	const std::string expectedUiFamily = uiFixture.getInfo().family;

	// Act
	manager.loadFont("debug", debugPath);
	manager.loadFont("ui", uiPath);
	std::string returnedDebugFamily = manager.getFont("debug").getInfo().family;
	std::string returnedUiFamily = manager.getFont("ui").getInfo().family;

	// Assert
	if (!debugFixtureLoaded || !uiFixtureLoaded || expectedDebugFamily == expectedUiFamily) {
		throw std::runtime_error("Font fixtures could not be loaded or are not distinct");
	}
	if (returnedDebugFamily != expectedDebugFamily || returnedUiFamily != expectedUiFamily) {
		throw std::runtime_error("Font manager returned the wrong fonts");
	}
}

void fontManagerNamesTest() {
	// Setup
	FontManager manager;
	const std::vector<std::string> expectedNames = { "debug", "ui" };
	const size_t expectedCount = 2;
	const bool expectedFound = true;
	const bool expectedMissing = false;

	// Act
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	manager.loadFont("ui", "Assets/TestAssets/alagard.ttf");
	const FontManager& constManager = manager;
	bool returnedDebugFound = constManager.containsFont("debug");
	bool returnedUiFound = manager.containsFont("ui");
	bool returnedMissing = manager.containsFont("missing");
	size_t returnedCount = manager.getFontPairs().size();
	std::vector<std::string> returnedNames;
	for (const auto& pair : manager.getFontPairs()) {
		returnedNames.push_back(pair.first);
	}

	// Assert
	if (returnedDebugFound != expectedFound || returnedUiFound != expectedFound || returnedMissing != expectedMissing || returnedCount != expectedCount || returnedNames != expectedNames) {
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
	sf::Text uiText;
	uiText.setFont(manager.getFont("ui"));
	const sf::Font* expectedAddress = uiText.getFont();
	const std::string expectedFamily = manager.getFont("ui").getInfo().family;
	const size_t expectedCount = 1;
	const bool expectedDebugFound = false;
	const bool expectedUiFound = true;

	// Act
	manager.removeFont("debug");
	bool returnedDebugFound = manager.containsFont("debug");
	bool returnedUiFound = manager.containsFont("ui");
	size_t returnedCount = manager.getFontPairs().size();
	std::string returnedFamily = manager.getFont("ui").getInfo().family;
	const sf::Font* returnedAddress = &manager.getFont("ui");
	const sf::Font* returnedTextAddress = uiText.getFont();

	// Assert
	if (returnedDebugFound != expectedDebugFound || returnedUiFound != expectedUiFound || returnedCount != expectedCount || returnedFamily != expectedFamily || returnedAddress != expectedAddress || returnedTextAddress != expectedAddress) {
		throw std::runtime_error("Removing a font did not preserve the other font");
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

void fontManagerEmptyErrorsTest() {
	// Setup
	FontManager manager;
	const bool expectedException = true;
	const size_t expectedCount = 0;
	bool getThrew = false;
	bool removeThrew = false;
	bool emptyNameThrew = false;
	const std::string missingPath = "Assets/TestAssets/missing-test-font.ttf";

	// Act
	try { manager.getFont("missing"); } catch (const std::runtime_error&) { getThrew = true; }
	try { manager.removeFont("missing"); } catch (const std::runtime_error&) { removeThrew = true; }
	try { manager.loadFont("", "Assets/TestAssets/arial.ttf"); } catch (const std::invalid_argument&) { emptyNameThrew = true; }
	TestSfmlErrors::expectLoadFailure("Failed to load font \"" + missingPath + "\"", [&]() { manager.loadFont("missing", missingPath); });
	size_t returnedCount = manager.getFontPairs().size();

	// Assert
	if (getThrew != expectedException || removeThrew != expectedException || emptyNameThrew != expectedException) {
		throw std::runtime_error("Font manager did not reject an invalid empty-manager operation");
	}
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed font load changed the manager");
	}
}

void fontManagerPopulatedErrorsTest() {
	// Setup
	FontManager manager;
	manager.loadFont("debug", "Assets/TestAssets/arial.ttf");
	const FontManager& constManager = manager;
	const bool expectedException = true;
	const bool expectedFound = true;
	const size_t expectedCount = 1;
	bool duplicateThrew = false;
	bool duplicateMissingFileThrew = false;
	bool getThrew = false;
	bool constGetThrew = false;
	bool removeThrew = false;

	// Act
	try { manager.loadFont("debug", "Assets/TestAssets/alagard.ttf"); } catch (const std::invalid_argument&) { duplicateThrew = true; }
	try { manager.loadFont("debug", "Assets/TestAssets/missing-test-font.ttf"); } catch (const std::invalid_argument&) { duplicateMissingFileThrew = true; }
	try { manager.getFont("missing"); } catch (const std::invalid_argument&) { getThrew = true; }
	try { constManager.getFont("missing"); } catch (const std::invalid_argument&) { constGetThrew = true; }
	try { manager.removeFont("missing"); } catch (const std::invalid_argument&) { removeThrew = true; }
	size_t returnedCount = manager.getFontPairs().size();
	bool returnedFound = manager.containsFont("debug");

	// Assert
	if (duplicateThrew != expectedException || duplicateMissingFileThrew != expectedException || getThrew != expectedException || constGetThrew != expectedException || removeThrew != expectedException) {
		throw std::runtime_error("Font manager did not reject an invalid populated-manager operation");
	}
	if (returnedCount != expectedCount || returnedFound != expectedFound) {
		throw std::runtime_error("Failed font operation changed the manager");
	}
}
