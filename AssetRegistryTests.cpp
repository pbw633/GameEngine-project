#include "AssetRegistryTests.h"
#include "AssetManager.h"
#include "ButtonManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "TextureManager.h"
#include "TestSfmlErrors.h"
#include <Windows.h>
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace {
class TemporaryFile {
public:
	TemporaryFile() {
		char directory[MAX_PATH];
		char file[MAX_PATH];
		DWORD length = GetTempPathA(MAX_PATH, directory);
		if (length == 0 || length >= MAX_PATH || !GetTempFileNameA(directory, "ast", 0, file)) {
			throw std::runtime_error("Could not create temporary test file");
		}
		path = file;
		std::replace(path.begin(), path.end(), '\\', '/');
	}
	~TemporaryFile() { std::remove(path.c_str()); }
	TemporaryFile(const TemporaryFile&) = delete;
	TemporaryFile& operator=(const TemporaryFile&) = delete;
	std::string path;
};

void writeRegistry(const std::string& path, const std::string& registry) {
	std::ofstream output(path);
	if (!(output << registry)) throw std::runtime_error("Could not write test registry");
}

template <typename Exception, typename Action>
void expectError(Action action) {
	try { action(); } catch (const Exception&) { return; }
	throw std::runtime_error("Expected registry operation to fail");
}
}

void assetRegistryLoadTest() {
	TextureManager defaultTextures;
	FontManager defaultFonts;
	defaultTextures.loadTextureFromRegistry("player");
	defaultFonts.loadFontFromRegistry("default");
	if (defaultTextures.getTexture("player").getSize().x == 0 || defaultFonts.getFont("default").getInfo().family.empty()) {
		throw std::runtime_error("Default registry assets did not load");
	}
	AssetManager defaultAssets;
	defaultAssets.loadTexture("player");
	defaultAssets.loadFont("default");
	if (!defaultAssets.getTextureManager().containsTexture("player") || !defaultAssets.getFontManager().containsFont("default")) {
		throw std::runtime_error("Asset manager did not use the default registry");
	}

	TemporaryFile registryFile;
	TemporaryFile soundFile;
	const sf::Int16 samples[] = { 0, 1000, -1000, 0 };
	sf::SoundBuffer fixture;
	if (!fixture.loadFromSamples(samples, 4, 1, 44100)) throw std::runtime_error("Could not create sound fixture");
	// saveToFile selects its format by extension.
	const std::string wavePath = soundFile.path + ".wav";
	struct WaveCleanup { std::string path; ~WaveCleanup() { std::remove(path.c_str()); } } cleanup{ wavePath };
	if (!fixture.saveToFile(wavePath)) throw std::runtime_error("Could not write sound fixture");

	const std::string registry =
		"# Same name in different sections\n[textures]\nshared = Assets/TestAssets/player.png\n"
		"[fonts]\nshared = Assets/TestAssets/alagard.ttf\n[sounds]\nshared = " + wavePath + "\nother = " + wavePath +
		"\n[button:play]\nposition = 200, 100\nsize = 160, 50\ntext = Play\nfont = shared\ntexture = shared\n"
		"textSize = 24\ntextColor = 10, 20, 30, 255\nshapeColor = 40, 50, 60, 200\nshowButtonShape = true\n"
		"[button:minimal]\nposition = -1.5, 2\nsize = 3, 4\ntext = A = B\nfont = shared\n";
	writeRegistry(registryFile.path, registry);
	AssetManager assets(registryFile.path);
	AssetManager otherAssets(registryFile.path);
	assets.loadTexture("shared");
	assets.loadFont("shared");
	assets.loadSound("shared");
	assets.loadButton("play");
	const AssetManager& constAssets = assets;
	if (!assets.getTextureManager().containsTexture("shared") ||
		!constAssets.getFontManager().containsFont("shared") ||
		constAssets.getSoundManager().getSound("shared").getSampleCount() != 4 ||
		!constAssets.getButtonManager().containsButton("play") ||
		otherAssets.getTextureManager().containsTexture("shared") ||
		otherAssets.getFontManager().containsFont("shared") ||
		otherAssets.getSoundManager().containsSound("shared") ||
		otherAssets.getButtonManager().containsButton("play")) {
		throw std::runtime_error("Asset manager did not delegate to independent managers");
	}
	const TextureManager& constTextures = constAssets.getTextureManager();
	if (&constTextures != &assets.getTextureManager()) throw std::runtime_error("Const texture manager is not the owned manager");
	bool assetButtonCalled = false;
	auto assetButton = assets.getButtonManager().createButton("play", [&assetButtonCalled]() { assetButtonCalled = true; });
	assetButton->executeButtonMethod();
	if (!assetButtonCalled) throw std::runtime_error("Asset manager button callback was not called");
	expectError<std::invalid_argument>([&]() { assets.loadFont("shared"); });
	expectError<std::invalid_argument>([&]() { assets.loadTexture("missing"); });
	assets.clear();
	if (assets.getTextureManager().containsTexture("shared") || assets.getFontManager().containsFont("shared") ||
		assets.getSoundManager().containsSound("shared") || assets.getButtonManager().containsButton("play")) {
		throw std::runtime_error("Asset manager clear did not clear all managers");
	}
	assets.loadFont("shared");
	assets.getFontManager().removeFont("shared");
	if (assets.getFontManager().containsFont("shared")) throw std::runtime_error("Owned font manager could not remove a font");

	TextureManager textures;
	FontManager fonts;
	SoundManager sounds;
	ButtonManager buttons;
	textures.loadTextureFromRegistry("shared", registryFile.path);
	fonts.loadFontFromRegistry("shared", registryFile.path);
	sounds.loadSoundFromRegistry("shared", registryFile.path);
	buttons.loadButtonFromRegistry("play", registryFile.path);
	buttons.loadButtonFromRegistry("minimal", registryFile.path);
	const auto& minimal = buttons.getButtonDefinition("minimal");
	if (minimal.position != sf::Vector2f(-1.5f, 2) || minimal.text != "A = B" ||
		minimal.textSize != 20 || minimal.textColor != sf::Color::Black ||
		minimal.shapeColor != sf::Color::White || minimal.showButtonShape || !minimal.textureLocation.empty()) {
		throw std::runtime_error("Button defaults or text parsing were incorrect");
	}

	if (textures.getTexture("shared").getSize().x == 0 || fonts.getFont("shared").getInfo().family.empty() ||
		sounds.getSound("shared").getSampleCount() != 4) {
		throw std::runtime_error("Registry loaded the wrong asset section");
	}
	sf::Sound sound(sounds.getSound("shared"));
	const sf::SoundBuffer* buffer = sound.getBuffer();
	sounds.loadSoundFromRegistry("other", registryFile.path);
	expectError<std::invalid_argument>([&]() { sounds.loadSoundFromRegistry("shared", registryFile.path); });
	sounds.removeSound("other");
	if (sound.getBuffer() != buffer || &sounds.getSound("shared") != buffer) {
		throw std::runtime_error("Sound buffer address changed");
	}
	const auto& definition = buttons.getButtonDefinition("play");
	if (definition.position != sf::Vector2f(200, 100) || definition.size != sf::Vector2f(160, 50) ||
		definition.fontLocation != "Assets/TestAssets/alagard.ttf" || definition.textureLocation != "Assets/TestAssets/player.png" ||
		definition.text != "Play" || definition.textSize != 24 || definition.textColor != sf::Color(10, 20, 30, 255) ||
		definition.shapeColor != sf::Color(40, 50, 60, 200) || !definition.showButtonShape) {
		throw std::runtime_error("Registry button definition did not match");
	}
	bool called = false;
	auto button = buttons.createButton("play", [&called]() { called = true; });
	button->executeButtonMethod();
	if (!called || button->getText().getString() != "Play" || button->getSize() != sf::Vector2f(160, 50)) {
		throw std::runtime_error("Registry button was not created correctly");
	}
	sound.resetBuffer();
	sounds.clear();
	if (sounds.containsSound("shared") || !sounds.getSoundPairs().empty()) throw std::runtime_error("Sound clear failed");
}

void assetRegistryErrorsTest() {
	expectError<std::invalid_argument>([]() { AssetManager assets(""); });
	TemporaryFile file;
	const std::string registry =
		"[textures]\nmissingFile=Assets/TestAssets/missing-registry-test.png\n"
		"[fonts]\nonlyFont=Assets/TestAssets/alagard.ttf\n[sounds]\n"
		"[button:bad]\nposition=0,0\nsize=1,1\nfont=missing\n"
		"[button:badColor]\nposition=0,0\nsize=1,1\nshapeColor=256,0,0,255\n";
	writeRegistry(file.path, registry);
	TextureManager textures;
	FontManager fonts;
	SoundManager sounds;
	ButtonManager buttons;
	expectError<std::invalid_argument>([&]() { textures.loadTextureFromRegistry("onlyFont", file.path); });
	TestSfmlErrors::expectLoadFailure("Failed to load image \"Assets/TestAssets/missing-registry-test.png\"", [&]() { textures.loadTextureFromRegistry("missingFile", file.path); });
	expectError<std::invalid_argument>([&]() { sounds.loadSoundFromRegistry("missing", file.path); });
	TestSfmlErrors::expectLoadFailure("Failed to open sound file \"Assets/TestAssets/missing-registry-test.wav\"", [&]() { sounds.loadSound("missing", "Assets/TestAssets/missing-registry-test.wav"); });
	expectError<std::invalid_argument>([&]() { sounds.getSound("missing"); });
	expectError<std::invalid_argument>([&]() { sounds.removeSound("missing"); });
	expectError<std::invalid_argument>([&]() { buttons.loadButtonFromRegistry("bad", file.path); });
	expectError<std::runtime_error>([&]() { buttons.loadButtonFromRegistry("badColor", file.path); });
	fonts.loadFontFromRegistry("onlyFont", file.path);
	expectError<std::invalid_argument>([&]() { fonts.loadFontFromRegistry("onlyFont", file.path); });
	expectError<std::runtime_error>([&]() { AssetManager::getAssetPath(file.path + ".missing", "fonts", "onlyFont"); });
	for (const std::string& invalid : {
		std::string("[fonts\nonlyFont=Assets/TestAssets/alagard.ttf\n"),
		std::string("[fonts]\nonlyFont=Assets/TestAssets/alagard.ttf\nonlyFont=other\n"),
		std::string("[fonts]\n[fonts]\n"), std::string("[unknown]\nx=y\n"),
		std::string("[fonts]\nonlyFont=\n"), std::string("onlyFont=Assets/TestAssets/alagard.ttf\n") }) {
		writeRegistry(file.path, invalid);
		expectError<std::runtime_error>([&]() { fonts.loadFontFromRegistry("onlyFont", file.path); });
	}
	for (const std::string& invalidField : { std::string("position=1,2,3\nsize=1,1\n"),
		std::string("position=1,2\nsize=1,1\nshowButtonShape=yes\n"),
		std::string("position=1,2\nsize=1,1\ntextSize=1.5\n"),
		std::string("position=1,2\nsize=1,1\nunknown=value\n"), std::string("size=1,1\n") }) {
		writeRegistry(file.path, "[button:invalid]\n" + invalidField);
		expectError<std::runtime_error>([&]() { buttons.loadButtonFromRegistry("invalid", file.path); });
	}
	if (!textures.getTexturePairs().empty() || !sounds.getSoundPairs().empty() || !buttons.getButtonDefinitions().empty() || fonts.getFontPairs().size() != 1) {
		throw std::runtime_error("Failed registry load changed a manager");
	}
}
