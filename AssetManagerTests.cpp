#include "AssetManagerTests.h"
#include "FontManager.h"
#include "TextureManager.h"
#include <stdexcept>

namespace {
template <typename Exception, typename Action>
void expectException(Action action, const char* message) {
	try {
		action();
	} catch (const Exception&) {
		return;
	}
	throw std::runtime_error(message);
}
}

void textureManagerLifecycleTest() {
	TextureManager manager;
	const std::string playerPath = "Textures/Player/testSprites2.png";
	const std::string menuPath = "Textures/Menu/pauseMenu.png";
	sf::Image playerImage;
	sf::Image menuImage;
	if (!playerImage.loadFromFile(playerPath) || !menuImage.loadFromFile(menuPath)) {
		throw std::runtime_error("Could not load texture test fixtures");
	}

	if (manager.containsTexture("player") || !manager.getTexturePairs().empty()) {
		throw std::runtime_error("Texture manager should start empty");
	}
	manager.loadTexture("player", playerPath);
	manager.loadTexture("menu", menuPath);
	if (!manager.containsTexture("player") || !manager.containsTexture("menu") || manager.containsTexture("missing") || manager.getTexturePairs().size() != 2) {
		throw std::runtime_error("Texture manager did not store the expected names");
	}
	if (manager.getTexture("player").getSize() != playerImage.getSize() || manager.getTexture("menu").getSize() != menuImage.getSize()) {
		throw std::runtime_error("Texture manager returned the wrong textures");
	}
	if (&manager.getTexture("player") != &manager.getTexturePairs()[0].second || manager.getTexturePairs()[0].first != "player" || manager.getTexturePairs()[1].first != "menu") {
		throw std::runtime_error("Texture lookup does not match stored pairs");
	}

	manager.unLoadTexture("player");
	if (manager.containsTexture("player") || !manager.containsTexture("menu") || manager.getTexturePairs().size() != 1 || manager.getTexture("menu").getSize() != menuImage.getSize()) {
		throw std::runtime_error("Removing a texture did not preserve the other texture");
	}
	manager.clear();
	if (!manager.getTexturePairs().empty() || manager.containsTexture("menu")) {
		throw std::runtime_error("Clearing textures did not empty the manager");
	}
}

void textureManagerErrorTest() {
	TextureManager manager;
	expectException<std::runtime_error>([&]() { manager.getTexture("missing"); }, "Getting a texture from an empty manager should throw");
	expectException<std::runtime_error>([&]() { manager.unLoadTexture("missing"); }, "Removing a texture from an empty manager should throw");
	expectException<std::runtime_error>([&]() { manager.loadTexture("missing", "Textures/missing-test-texture.png"); }, "Loading a missing texture should throw");
	if (!manager.getTexturePairs().empty()) {
		throw std::runtime_error("Failed texture load changed the manager");
	}
	manager.loadTexture("player", "Textures/Player/testSprites2.png");
	expectException<std::invalid_argument>([&]() { manager.loadTexture("player", "Textures/Menu/pauseMenu.png"); }, "Duplicate texture names should throw");
	expectException<std::invalid_argument>([&]() { manager.getTexture("missing"); }, "Getting an unknown texture should throw");
	expectException<std::invalid_argument>([&]() { manager.unLoadTexture("missing"); }, "Removing an unknown texture should throw");
	if (manager.getTexturePairs().size() != 1 || !manager.containsTexture("player")) {
		throw std::runtime_error("Failed texture operation changed the manager");
	}
}

void fontManagerLifecycleTest() {
	FontManager manager;
	const std::string debugPath = "Fonts/ARIAL.TTF";
	const std::string uiPath = "Fonts/alagard.ttf";
	sf::Font debugFont;
	sf::Font uiFont;
	if (!debugFont.loadFromFile(debugPath) || !uiFont.loadFromFile(uiPath)) {
		throw std::runtime_error("Could not load font test fixtures");
	}
	if (debugFont.getInfo().family == uiFont.getInfo().family) {
		throw std::runtime_error("Font fixtures should have different families");
	}

	if (manager.containsFont("debug") || !manager.getFontPairs().empty()) {
		throw std::runtime_error("Font manager should start empty");
	}
	manager.loadFont("debug", debugPath);
	manager.loadFont("ui", uiPath);
	if (!manager.containsFont("debug") || !manager.containsFont("ui") || manager.containsFont("missing") || manager.getFontPairs().size() != 2) {
		throw std::runtime_error("Font manager did not store the expected names");
	}
	if (manager.getFont("debug").getInfo().family != debugFont.getInfo().family || manager.getFont("ui").getInfo().family != uiFont.getInfo().family) {
		throw std::runtime_error("Font manager returned the wrong fonts");
	}
	if (&manager.getFont("debug") != &manager.getFontPairs()[0].second || manager.getFontPairs()[0].first != "debug" || manager.getFontPairs()[1].first != "ui") {
		throw std::runtime_error("Font lookup does not match stored pairs");
	}

	manager.removeFont("debug");
	if (manager.containsFont("debug") || !manager.containsFont("ui") || manager.getFontPairs().size() != 1 || manager.getFont("ui").getInfo().family != uiFont.getInfo().family) {
		throw std::runtime_error("Removing a font did not preserve the other font");
	}
	manager.clear();
	if (!manager.getFontPairs().empty() || manager.containsFont("ui")) {
		throw std::runtime_error("Clearing fonts did not empty the manager");
	}
}

void fontManagerErrorTest() {
	FontManager manager;
	expectException<std::runtime_error>([&]() { manager.getFont("missing"); }, "Getting a font from an empty manager should throw");
	expectException<std::runtime_error>([&]() { manager.removeFont("missing"); }, "Removing a font from an empty manager should throw");
	expectException<std::runtime_error>([&]() { manager.loadFont("missing", "Fonts/missing-test-font.ttf"); }, "Loading a missing font should throw");
	if (!manager.getFontPairs().empty()) {
		throw std::runtime_error("Failed font load changed the manager");
	}
	manager.loadFont("debug", "Fonts/ARIAL.TTF");
	expectException<std::invalid_argument>([&]() { manager.loadFont("debug", "Fonts/alagard.ttf"); }, "Duplicate font names should throw");
	expectException<std::invalid_argument>([&]() { manager.getFont("missing"); }, "Getting an unknown font should throw");
	expectException<std::invalid_argument>([&]() { manager.removeFont("missing"); }, "Removing an unknown font should throw");
	if (manager.getFontPairs().size() != 1 || !manager.containsFont("debug")) {
		throw std::runtime_error("Failed font operation changed the manager");
	}
}
