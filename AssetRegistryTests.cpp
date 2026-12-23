#include "AssetRegistryTests.h"
#include "AssetManager.h"
#include "BasicMenu.h"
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
#include <vector>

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

// A short wave file written next to a temporary file. saveToFile selects its format by extension.
class SoundFixture {
public:
	SoundFixture() {
		const sf::Int16 samples[] = { 0, 1000, -1000, 0 };
		sf::SoundBuffer buffer;
		if (!buffer.loadFromSamples(samples, 4, 1, 44100)) throw std::runtime_error("Could not create sound fixture");
		wavePath = file.path + ".wav";
		if (!buffer.saveToFile(wavePath)) throw std::runtime_error("Could not write sound fixture");
	}
	~SoundFixture() { std::remove(wavePath.c_str()); }
	SoundFixture(const SoundFixture&) = delete;
	SoundFixture& operator=(const SoundFixture&) = delete;
	std::string wavePath;

private:
	TemporaryFile file;
};

// Registry with the name "shared" in every asset section and two buttons.
class SharedRegistry {
public:
	SharedRegistry() {
		const std::string registry =
			"# Same name in different sections\n[textures]\nshared = Assets/TestAssets/player.png\n"
			"[fonts]\nshared = Assets/TestAssets/alagard.ttf\n[sounds]\nshared = " + sound.wavePath + "\nother = " + sound.wavePath +
			"\n[button:play]\nposition = 200, 100\nsize = 160, 50\ntext = Play\nfont = shared\ntexture = shared\n"
			"textSize = 24\ntextColor = 10, 20, 30, 255\nshapeColor = 40, 50, 60, 200\nshowButtonShape = true\n"
			"[button:minimal]\nposition = -1.5, 2\nsize = 3, 4\ntext = A = B\nfont = shared\n";
		writeRegistry(file.path, registry);
	}
	const std::string& path() const { return file.path; }

private:
	SoundFixture sound;
	TemporaryFile file;
};

// Registry whose entries are meant to fail when loaded.
class FailingRegistry {
public:
	FailingRegistry() {
		const std::string registry =
			"[textures]\nmissingFile=Assets/TestAssets/missing-registry-test.png\n"
			"[fonts]\nonlyFont=Assets/TestAssets/alagard.ttf\n[sounds]\n"
			"[button:bad]\nposition=0,0\nsize=1,1\nfont=missing\n"
			"[button:badColor]\nposition=0,0\nsize=1,1\nshapeColor=256,0,0,255\n";
		writeRegistry(file.path, registry);
	}
	const std::string& path() const { return file.path; }

private:
	TemporaryFile file;
};
}

void assetRegistryDefaultTextureLoadTest() {
	// Setup
	TextureManager textures;
	const bool expectedLoaded = true;

	// Act
	textures.loadTextureFromRegistry("player");
	const bool returnedLoaded = textures.getTexture("player").getSize().x != 0;

	// Assert
	if (returnedLoaded != expectedLoaded) {
		throw std::runtime_error("Default registry texture did not load");
	}
}

void assetRegistryDefaultFontLoadTest() {
	// Setup
	FontManager fonts;
	const bool expectedLoaded = true;

	// Act
	fonts.loadFontFromRegistry("default");
	const bool returnedLoaded = !fonts.getFont("default").getInfo().family.empty();

	// Assert
	if (returnedLoaded != expectedLoaded) {
		throw std::runtime_error("Default registry font did not load");
	}
}

void assetManagerDefaultRegistryTest() {
	// Setup
	AssetManager assets;
	const bool expectedTextureFound = true;
	const bool expectedFontFound = true;

	// Act
	assets.loadTexture("player");
	assets.loadFont("default");
	const bool returnedTextureFound = assets.getTextureManager().containsTexture("player");
	const bool returnedFontFound = assets.getFontManager().containsFont("default");

	// Assert
	if (returnedTextureFound != expectedTextureFound) {
		throw std::runtime_error("Asset manager did not load the default registry texture");
	}
	if (returnedFontFound != expectedFontFound) {
		throw std::runtime_error("Asset manager did not load the default registry font");
	}
}

void assetRegistrySharedNameTextureTest() {
	// Setup
	SharedRegistry registry;
	TextureManager textures;
	const bool expectedLoaded = true;

	// Act
	textures.loadTextureFromRegistry("shared", registry.path());
	const bool returnedLoaded = textures.getTexture("shared").getSize().x != 0;

	// Assert
	if (returnedLoaded != expectedLoaded) {
		throw std::runtime_error("Registry did not load the texture section entry");
	}
}

void assetRegistrySharedNameFontTest() {
	// Setup
	SharedRegistry registry;
	FontManager fonts;
	const bool expectedLoaded = true;

	// Act
	fonts.loadFontFromRegistry("shared", registry.path());
	const bool returnedLoaded = !fonts.getFont("shared").getInfo().family.empty();

	// Assert
	if (returnedLoaded != expectedLoaded) {
		throw std::runtime_error("Registry did not load the font section entry");
	}
}

void assetRegistrySharedNameSoundTest() {
	// Setup
	SharedRegistry registry;
	SoundManager sounds;
	const size_t expectedSampleCount = 4;

	// Act
	sounds.loadSoundFromRegistry("shared", registry.path());
	const size_t returnedSampleCount = sounds.getSound("shared").getSampleCount();

	// Assert
	if (returnedSampleCount != expectedSampleCount) {
		throw std::runtime_error("Registry did not load the sound section entry");
	}
}

void assetManagerLoadAllAssetTypesTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	const bool expectedFound = true;

	// Act
	assets.loadTexture("shared");
	assets.loadFont("shared");
	assets.loadSound("shared");
	assets.loadButton("play");
	const bool returnedTextureFound = assets.getTextureManager().containsTexture("shared");
	const bool returnedFontFound = assets.getFontManager().containsFont("shared");
	const bool returnedSoundFound = assets.getSoundManager().containsSound("shared");
	const bool returnedButtonFound = assets.getButtonManager().containsButton("play");

	// Assert
	if (returnedTextureFound != expectedFound) {
		throw std::runtime_error("Asset manager did not load the texture");
	}
	if (returnedFontFound != expectedFound) {
		throw std::runtime_error("Asset manager did not load the font");
	}
	if (returnedSoundFound != expectedFound) {
		throw std::runtime_error("Asset manager did not load the sound");
	}
	if (returnedButtonFound != expectedFound) {
		throw std::runtime_error("Asset manager did not load the button");
	}
}

void assetManagerIndependentManagersTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	AssetManager otherAssets(registry.path());
	const bool expectedFound = false;

	// Act
	assets.loadTexture("shared");
	assets.loadFont("shared");
	assets.loadSound("shared");
	assets.loadButton("play");
	const bool returnedTextureFound = otherAssets.getTextureManager().containsTexture("shared");
	const bool returnedFontFound = otherAssets.getFontManager().containsFont("shared");
	const bool returnedSoundFound = otherAssets.getSoundManager().containsSound("shared");
	const bool returnedButtonFound = otherAssets.getButtonManager().containsButton("play");

	// Assert
	if (returnedTextureFound != expectedFound) {
		throw std::runtime_error("Loading a texture in one asset manager changed another");
	}
	if (returnedFontFound != expectedFound) {
		throw std::runtime_error("Loading a font in one asset manager changed another");
	}
	if (returnedSoundFound != expectedFound) {
		throw std::runtime_error("Loading a sound in one asset manager changed another");
	}
	if (returnedButtonFound != expectedFound) {
		throw std::runtime_error("Loading a button in one asset manager changed another");
	}
}

void assetManagerConstTextureManagerTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	const AssetManager& constAssets = assets;
	const TextureManager* expectedAddress = &assets.getTextureManager();

	// Act
	const TextureManager* returnedAddress = &constAssets.getTextureManager();

	// Assert
	if (returnedAddress != expectedAddress) {
		throw std::runtime_error("Const texture manager is not the owned manager");
	}
}

void assetManagerButtonCallbackTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	assets.loadButton("play");
	bool called = false;
	const bool expectedCalled = true;

	// Act
	auto button = assets.getButtonManager().createButton("play", [&called]() { called = true; });
	button->executeButtonMethod();

	// Assert
	if (called != expectedCalled) {
		throw std::runtime_error("Asset manager button callback was not called");
	}
}

void assetManagerLoadFontTwiceTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	assets.loadFont("shared");
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { assets.loadFont("shared"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading the same font twice should throw");
	}
}

void assetManagerLoadMissingTextureTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { assets.loadTexture("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a texture missing from the registry should throw");
	}
}

void assetManagerClearTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	assets.loadTexture("shared");
	assets.loadFont("shared");
	assets.loadSound("shared");
	assets.loadButton("play");
	const bool expectedFound = false;

	// Act
	assets.clear();
	const bool returnedTextureFound = assets.getTextureManager().containsTexture("shared");
	const bool returnedFontFound = assets.getFontManager().containsFont("shared");
	const bool returnedSoundFound = assets.getSoundManager().containsSound("shared");
	const bool returnedButtonFound = assets.getButtonManager().containsButton("play");

	// Assert
	if (returnedTextureFound != expectedFound) {
		throw std::runtime_error("Asset manager clear did not clear the textures");
	}
	if (returnedFontFound != expectedFound) {
		throw std::runtime_error("Asset manager clear did not clear the fonts");
	}
	if (returnedSoundFound != expectedFound) {
		throw std::runtime_error("Asset manager clear did not clear the sounds");
	}
	if (returnedButtonFound != expectedFound) {
		throw std::runtime_error("Asset manager clear did not clear the buttons");
	}
}

void assetManagerRemoveFontTest() {
	// Setup
	SharedRegistry registry;
	AssetManager assets(registry.path());
	assets.loadFont("shared");
	const bool expectedFound = false;

	// Act
	assets.getFontManager().removeFont("shared");
	const bool returnedFound = assets.getFontManager().containsFont("shared");

	// Assert
	if (returnedFound != expectedFound) {
		throw std::runtime_error("Owned font manager could not remove a font");
	}
}

void assetRegistryButtonMinimalTextTest() {
	// Setup
	SharedRegistry registry;
	ButtonManager buttons;
	const sf::Vector2f expectedPosition(-1.5f, 2.f);
	const std::string expectedText = "A = B";

	// Act
	buttons.loadButtonFromRegistry("minimal", registry.path());
	const BasicButtonDefinition& returned = buttons.getButtonDefinition("minimal");

	// Assert
	if (returned.position != expectedPosition) {
		throw std::runtime_error("Minimal button position was parsed incorrectly");
	}
	if (returned.text != expectedText) {
		throw std::runtime_error("Button text containing = was parsed incorrectly");
	}
}

void assetRegistryButtonDefaultsTest() {
	// Setup
	SharedRegistry registry;
	ButtonManager buttons;
	const unsigned int expectedTextSize = 20;
	const sf::Color expectedTextColor = sf::Color::Black;
	const sf::Color expectedShapeColor = sf::Color::White;
	const bool expectedShowShape = false;
	const bool expectedTextureLocationEmpty = true;

	// Act
	buttons.loadButtonFromRegistry("minimal", registry.path());
	const BasicButtonDefinition& returned = buttons.getButtonDefinition("minimal");

	// Assert
	if (returned.textSize != expectedTextSize) {
		throw std::runtime_error("Button default text size is wrong");
	}
	if (returned.textColor != expectedTextColor) {
		throw std::runtime_error("Button default text color is wrong");
	}
	if (returned.shapeColor != expectedShapeColor) {
		throw std::runtime_error("Button default shape color is wrong");
	}
	if (returned.showButtonShape != expectedShowShape) {
		throw std::runtime_error("Button default shape visibility is wrong");
	}
	if (returned.textureLocation.empty() != expectedTextureLocationEmpty) {
		throw std::runtime_error("Button default texture location should be empty");
	}
}

void assetRegistryButtonDefinitionTest() {
	// Setup
	SharedRegistry registry;
	ButtonManager buttons;
	const sf::Vector2f expectedPosition(200.f, 100.f);
	const sf::Vector2f expectedSize(160.f, 50.f);
	const std::string expectedFontLocation = "Assets/TestAssets/alagard.ttf";
	const std::string expectedTextureLocation = "Assets/TestAssets/player.png";
	const std::string expectedText = "Play";
	const unsigned int expectedTextSize = 24;
	const sf::Color expectedTextColor(10, 20, 30, 255);
	const sf::Color expectedShapeColor(40, 50, 60, 200);
	const bool expectedShowShape = true;

	// Act
	buttons.loadButtonFromRegistry("play", registry.path());
	const BasicButtonDefinition& returned = buttons.getButtonDefinition("play");

	// Assert
	if (returned.position != expectedPosition) {
		throw std::runtime_error("Button definition position did not match");
	}
	if (returned.size != expectedSize) {
		throw std::runtime_error("Button definition size did not match");
	}
	if (returned.fontLocation != expectedFontLocation) {
		throw std::runtime_error("Button definition font location did not match");
	}
	if (returned.textureLocation != expectedTextureLocation) {
		throw std::runtime_error("Button definition texture location did not match");
	}
	if (returned.text != expectedText) {
		throw std::runtime_error("Button definition text did not match");
	}
	if (returned.textSize != expectedTextSize) {
		throw std::runtime_error("Button definition text size did not match");
	}
	if (returned.textColor != expectedTextColor) {
		throw std::runtime_error("Button definition text color did not match");
	}
	if (returned.shapeColor != expectedShapeColor) {
		throw std::runtime_error("Button definition shape color did not match");
	}
	if (returned.showButtonShape != expectedShowShape) {
		throw std::runtime_error("Button definition shape visibility did not match");
	}
}

void assetRegistryButtonCreateTest() {
	// Setup
	SharedRegistry registry;
	ButtonManager buttons;
	buttons.loadButtonFromRegistry("play", registry.path());
	const std::string expectedText = "Play";
	const sf::Vector2f expectedSize(160.f, 50.f);
	const sf::Vector2f expectedPosition(200.f, 100.f);

	// Act
	auto button = buttons.createButton("play", []() {});
	const std::string returnedText = button->getText().getString();
	const sf::Vector2f returnedSize = button->getSize();
	const sf::Vector2f returnedPosition = button->getButtonPosition();

	// Assert
	if (returnedText != expectedText) {
		throw std::runtime_error("Created button has the wrong text");
	}
	if (returnedSize != expectedSize) {
		throw std::runtime_error("Created button has the wrong size");
	}
	if (returnedPosition != expectedPosition) {
		throw std::runtime_error("Created button has the wrong position");
	}
}

void assetRegistryButtonCallbackTest() {
	// Setup
	SharedRegistry registry;
	ButtonManager buttons;
	buttons.loadButtonFromRegistry("play", registry.path());
	bool called = false;
	const bool expectedCalled = true;

	// Act
	auto button = buttons.createButton("play", [&called]() { called = true; });
	button->executeButtonMethod();

	// Assert
	if (called != expectedCalled) {
		throw std::runtime_error("Created button did not call its callback");
	}
}

void assetRegistrySoundBufferAddressTest() {
	// Setup
	SharedRegistry registry;
	SoundManager sounds;
	sounds.loadSoundFromRegistry("shared", registry.path());
	sf::Sound sound(sounds.getSound("shared"));
	const sf::SoundBuffer* expectedAddress = sound.getBuffer();

	// Act
	sounds.loadSoundFromRegistry("other", registry.path());
	sounds.removeSound("other");
	const sf::SoundBuffer* returnedSoundAddress = sound.getBuffer();
	const sf::SoundBuffer* returnedManagerAddress = &sounds.getSound("shared");
	sound.resetBuffer();

	// Assert
	if (returnedSoundAddress != expectedAddress) {
		throw std::runtime_error("Sound buffer used by a sound changed address");
	}
	if (returnedManagerAddress != expectedAddress) {
		throw std::runtime_error("Sound buffer in the manager changed address");
	}
}

void assetRegistrySoundDuplicateLoadTest() {
	// Setup
	SharedRegistry registry;
	SoundManager sounds;
	sounds.loadSoundFromRegistry("shared", registry.path());
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.loadSoundFromRegistry("shared", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading the same sound twice should throw");
	}
}

void assetRegistrySoundClearTest() {
	// Setup
	SharedRegistry registry;
	SoundManager sounds;
	sounds.loadSoundFromRegistry("shared", registry.path());
	const bool expectedFound = false;
	const bool expectedEmpty = true;

	// Act
	sounds.clear();
	const bool returnedFound = sounds.containsSound("shared");
	const bool returnedEmpty = sounds.getSoundPairs().empty();

	// Assert
	if (returnedFound != expectedFound) {
		throw std::runtime_error("Sound clear did not remove the sound");
	}
	if (returnedEmpty != expectedEmpty) {
		throw std::runtime_error("Sound clear did not empty the manager");
	}
}

void assetManagerEmptyRegistryPathTest() {
	// Setup
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([]() { AssetManager assets(""); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Asset manager with an empty registry path should throw");
	}
}

void assetRegistryTextureWrongSectionTest() {
	// Setup
	FailingRegistry registry;
	TextureManager textures;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { textures.loadTextureFromRegistry("onlyFont", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a font name as a texture should throw");
	}
}

void assetRegistryTextureMissingFileTest() {
	// Setup
	FailingRegistry registry;
	TextureManager textures;
	const std::string expectedDiagnostic = "Failed to load image \"Assets/TestAssets/missing-registry-test.png\"";

	// Act and Assert
	TestSfmlErrors::expectLoadFailure(expectedDiagnostic, [&]() { textures.loadTextureFromRegistry("missingFile", registry.path()); });
}

void assetRegistryFailedTextureLoadKeepsManagerEmptyTest() {
	// Setup
	FailingRegistry registry;
	TextureManager textures;
	const size_t expectedCount = 0;

	// Act
	TestExceptions::throwsException<std::invalid_argument>([&]() { textures.loadTextureFromRegistry("onlyFont", registry.path()); });
	TestSfmlErrors::expectLoadFailure("Failed to load image", [&]() { textures.loadTextureFromRegistry("missingFile", registry.path()); });
	const size_t returnedCount = textures.getTexturePairs().size();

	// Assert
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed registry texture load changed the manager");
	}
}

void assetRegistrySoundMissingNameTest() {
	// Setup
	FailingRegistry registry;
	SoundManager sounds;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.loadSoundFromRegistry("missing", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a sound missing from the registry should throw");
	}
}

void assetRegistrySoundMissingFileTest() {
	// Setup
	SoundManager sounds;
	const std::string missingPath = "Assets/TestAssets/missing-registry-test.wav";
	const std::string expectedDiagnostic = "Failed to open sound file \"" + missingPath + "\"";

	// Act and Assert
	TestSfmlErrors::expectLoadFailure(expectedDiagnostic, [&]() { sounds.loadSound("missing", missingPath); });
}

void assetRegistrySoundGetMissingTest() {
	// Setup
	SoundManager sounds;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.getSound("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Getting a missing sound should throw");
	}
}

void assetRegistrySoundRemoveMissingTest() {
	// Setup
	SoundManager sounds;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.removeSound("missing"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Removing a missing sound should throw");
	}
}

void assetRegistryFailedSoundLoadKeepsManagerEmptyTest() {
	// Setup
	FailingRegistry registry;
	SoundManager sounds;
	const size_t expectedCount = 0;

	// Act
	TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.loadSoundFromRegistry("missing", registry.path()); });
	TestExceptions::throwsException<std::invalid_argument>([&]() { sounds.removeSound("missing"); });
	const size_t returnedCount = sounds.getSoundPairs().size();

	// Assert
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed registry sound operation changed the manager");
	}
}

void assetRegistryButtonMissingFontTest() {
	// Setup
	FailingRegistry registry;
	ButtonManager buttons;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { buttons.loadButtonFromRegistry("bad", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a button with a missing font should throw");
	}
}

void assetRegistryButtonBadColorTest() {
	// Setup
	FailingRegistry registry;
	ButtonManager buttons;
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { buttons.loadButtonFromRegistry("badColor", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading a button with an invalid color should throw");
	}
}

void assetRegistryFailedButtonLoadKeepsManagerEmptyTest() {
	// Setup
	FailingRegistry registry;
	ButtonManager buttons;
	const size_t expectedCount = 0;

	// Act
	TestExceptions::throwsException<std::invalid_argument>([&]() { buttons.loadButtonFromRegistry("bad", registry.path()); });
	TestExceptions::throwsException<std::runtime_error>([&]() { buttons.loadButtonFromRegistry("badColor", registry.path()); });
	const size_t returnedCount = buttons.getButtonDefinitions().size();

	// Assert
	if (returnedCount != expectedCount) {
		throw std::runtime_error("Failed registry button load changed the manager");
	}
}

void assetRegistryFontDuplicateLoadTest() {
	// Setup
	FailingRegistry registry;
	FontManager fonts;
	fonts.loadFontFromRegistry("onlyFont", registry.path());
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::invalid_argument>([&]() { fonts.loadFontFromRegistry("onlyFont", registry.path()); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Loading the same registry font twice should throw");
	}
}

void assetRegistryMissingRegistryFileTest() {
	// Setup
	FailingRegistry registry;
	const std::string missingRegistryPath = registry.path() + ".missing";
	const bool expectedException = true;

	// Act
	const bool returnedException = TestExceptions::throwsException<std::runtime_error>([&]() { AssetManager::getAssetPath(missingRegistryPath, "fonts", "onlyFont"); });

	// Assert
	if (returnedException != expectedException) {
		throw std::runtime_error("Reading a missing registry file should throw");
	}
}

namespace {
	struct InvalidRegistryCase {
		const char* description;
		std::string registry;
	};

	const std::vector<InvalidRegistryCase> invalidRegistryCases = {
		{ "unclosed section", "[fonts\nonlyFont=Assets/TestAssets/alagard.ttf\n" },
		{ "duplicate key", "[fonts]\nonlyFont=Assets/TestAssets/alagard.ttf\nonlyFont=other\n" },
		{ "duplicate section", "[fonts]\n[fonts]\n" },
		{ "unknown section", "[unknown]\nx=y\n" },
		{ "empty value", "[fonts]\nonlyFont=\n" },
		{ "key outside section", "onlyFont=Assets/TestAssets/alagard.ttf\n" }
	};

	const std::vector<InvalidRegistryCase> invalidButtonFieldCases = {
		{ "three position values", "position=1,2,3\nsize=1,1\n" },
		{ "invalid boolean", "position=1,2\nsize=1,1\nshowButtonShape=yes\n" },
		{ "fractional text size", "position=1,2\nsize=1,1\ntextSize=1.5\n" },
		{ "unknown key", "position=1,2\nsize=1,1\nunknown=value\n" },
		{ "missing position", "size=1,1\n" }
	};
}

void assetRegistryInvalidSyntaxTest() {
	// Setup
	TemporaryFile file;
	FontManager fonts;
	const bool expectedException = true;

	// Act
	std::vector<bool> returnedExceptions;
	for (const InvalidRegistryCase& testCase : invalidRegistryCases) {
		writeRegistry(file.path, testCase.registry);
		returnedExceptions.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { fonts.loadFontFromRegistry("onlyFont", file.path); }));
	}

	// Assert
	for (size_t i = 0; i < invalidRegistryCases.size(); i++) {
		if (returnedExceptions[i] != expectedException) {
			throw std::runtime_error(std::string("Invalid registry should throw: ") + invalidRegistryCases[i].description);
		}
	}
}

void assetRegistryInvalidButtonFieldTest() {
	// Setup
	TemporaryFile file;
	ButtonManager buttons;
	const bool expectedException = true;

	// Act
	std::vector<bool> returnedExceptions;
	for (const InvalidRegistryCase& testCase : invalidButtonFieldCases) {
		writeRegistry(file.path, "[button:invalid]\n" + testCase.registry);
		returnedExceptions.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { buttons.loadButtonFromRegistry("invalid", file.path); }));
	}

	// Assert
	for (size_t i = 0; i < invalidButtonFieldCases.size(); i++) {
		if (returnedExceptions[i] != expectedException) {
			throw std::runtime_error(std::string("Invalid button field should throw: ") + invalidButtonFieldCases[i].description);
		}
	}
}

void assetManagerCreateObjectWithoutContextTest() {
	// Setup
	TemporaryFile definition;
	TemporaryFile registry;
	writeRegistry(definition.path, "{\"formatVersion\":1,\"type\":\"TestNumber\"}");
	writeRegistry(registry.path, "[objects]\nnumber=" + definition.path + "\n");
	AssetManager assets(registry.path);
	assets.getObjectFactory().registerType<int>("TestNumber", [](const std::string&, const ObjectFactory::Context&) {
		return std::make_unique<int>(42);
	});
	const int expected = 42;

	// Act
	auto actual = assets.createObject<int>("number");

	// Assert
	if (*actual != expected) {
		throw std::runtime_error("Object creation without context failed");
	}
}

void assetManagerCreateObjectPartialContextTest() {
	// Setup
	TemporaryFile definition;
	TemporaryFile registry;
	writeRegistry(definition.path, "{\"formatVersion\":1,\"type\":\"TestAction\"}");
	writeRegistry(registry.path, "[objects]\nitem=" + definition.path + "\n");
	AssetManager assets(registry.path);
	assets.getObjectFactory().registerType<int>("TestAction", [](const std::string&, const ObjectFactory::Context& context) {
		context.actions.at("created")();
		return std::make_unique<int>(1);
	});
	ObjectFactory::Context context;
	bool invoked = false;
	context.actions["created"] = [&invoked]() { invoked = true; };
	const bool expected = true;

	// Act
	auto actual = assets.createObject<int>("item", context);

	// Assert
	if (invoked != expected || *actual != 1) {
		throw std::runtime_error("Object creation with partial context failed");
	}
}

void assetManagerCreatePauseMenuTest() {
	// Setup
	ObjectFactory::Context context;
	context.windowSize = { 1200, 900 };
	context.actions["closeWindow"] = []() {};
	const sf::Vector2f expectedSize(960.f, 540.f);

	// Act
	std::unique_ptr<BasicMenu> actual;
	{
		AssetManager assets;
		actual = assets.createObject<BasicMenu>("PauseMenu", context);
	}
	if (actual->getButtons().size() != 2) {
		throw std::runtime_error("Pause menu must have two buttons");
	}
	const sf::RectangleShape& first = actual->getSpritePartition(0);
	const sf::RectangleShape& last = actual->getSpritePartition(8);
	const sf::RectangleShape& center = actual->getSpritePartition(4);
	const sf::FloatRect topLeft(first.getPosition(), first.getSize());
	const sf::FloatRect bottomRight(last.getPosition(), last.getSize());
	const sf::FloatRect middle(center.getPosition(), center.getSize());
	const auto& top = static_cast<BasicButton&>(*actual->getButtons()[0]).getButtonShape().getGlobalBounds();
	const auto& bottom = static_cast<BasicButton&>(*actual->getButtons()[1]).getButtonShape().getGlobalBounds();

	// Assert
	if (actual->getToggleState() || actual->getButtons().size() != 2 ||
		std::abs(bottomRight.left + bottomRight.width - topLeft.left - expectedSize.x) > 0.01f ||
		std::abs(bottomRight.top + bottomRight.height - topLeft.top - expectedSize.y) > 0.01f ||
		std::abs(top.top - middle.top) > 0.01f ||
		std::abs(bottom.top + bottom.height - (middle.top + middle.height)) > 0.01f ||
		top.top + top.height > bottom.top || bottom.top + bottom.height > actual->getSpritePartition(7).getPosition().y + 0.01f ||
		actual->getCenterSprite().getTexture() != &actual->getTexture()) {
		throw std::runtime_error("Created pause menu has incorrect geometry or ownership");
	}
}

void assetManagerCreatePauseMenuMissingWindowTest() {
	// Setup
	AssetManager assets;
	const sf::Vector2f expectedSize(1520.f, 600.f);

	// Act
	auto menu = assets.createObject<BasicMenu>("PauseMenu");
	const sf::RectangleShape& first = menu->getSpritePartition(0);
	const sf::RectangleShape& last = menu->getSpritePartition(8);
	const sf::Vector2f actualSize(last.getPosition() + last.getSize() - first.getPosition());

	// Assert
	if (std::abs(actualSize.x - expectedSize.x) > 0.01f || std::abs(actualSize.y - expectedSize.y) > 0.01f) {
		throw std::runtime_error("Pause menu did not use its default window size");
	}
}

void assetManagerPauseMenuSizeOverrideTest() {
	// Setup
	AssetManager assets;
	ObjectFactory::Context context;
	context.menuSize = { 700.f, 0.f };
	const sf::Vector2f expectedSize(700.f, 600.f);

	// Act
	auto menu = assets.createObject<BasicMenu>("PauseMenu", context);
	const sf::RectangleShape& first = menu->getSpritePartition(0);
	const sf::RectangleShape& last = menu->getSpritePartition(8);
	const sf::Vector2f actualSize(last.getPosition() + last.getSize() - first.getPosition());

	// Assert
	if (std::abs(actualSize.x - expectedSize.x) > 0.01f || std::abs(actualSize.y - expectedSize.y) > 0.01f) {
		throw std::runtime_error("Pause menu size override or default height was not applied");
	}
}

void assetManagerPauseMenuDefaultActionsTest() {
	// Setup
	AssetManager assets;
	auto menu = assets.createObject<BasicMenu>("PauseMenu");
	menu->setToggleMenuStatus(true);
	const sf::FloatRect middle = menu->getSpritePartition(4).getGlobalBounds();
	const sf::Vector2i exitPoint(static_cast<int>(middle.left + middle.width / 2), static_cast<int>(middle.top + middle.height * 0.1f));
	const sf::Vector2i resumePoint(static_cast<int>(middle.left + middle.width / 2), static_cast<int>(middle.top + middle.height * 0.9f));

	// Act
	const bool exitPressed = menu->handleButtonsPressed(exitPoint);
	const bool resumePressed = menu->handleButtonsPressed(resumePoint);

	// Assert
	if (menu->getButtons().size() != 1 || exitPressed || !resumePressed || menu->getToggleState()) {
		throw std::runtime_error("Default pause menu should only have a working close-menu button");
	}
}

void assetManagerPauseMenuButtonDragTest() {
	// Setup
	AssetManager assets;
	auto menu = assets.createObject<BasicMenu>("PauseMenu");
	menu->toggleMenuDecomposition();
	menu->setDraggedStatus(true);
	const sf::RectangleShape& lower = menu->getSpritePartition(7);
	const sf::Vector2i dragPoint(static_cast<int>(lower.getPosition().x + lower.getSize().x / 2.f),
		static_cast<int>(lower.getPosition().y + lower.getSize().y / 2.f - 15.f));
	const float previousBottom = lower.getPosition().y;

	// Act
	menu->handleByDrag(dragPoint);
	const sf::RectangleShape& middle = menu->getSpritePartition(4);
	const sf::FloatRect bottom = static_cast<BasicButton&>(*menu->getButtons()[0]).getButtonShape().getGlobalBounds();

	// Assert
	if (menu->getSpritePartition(7).getPosition().y >= previousBottom ||
		std::abs(bottom.top + bottom.height - (middle.getPosition().y + middle.getSize().y)) > 0.01f ||
		bottom.top + bottom.height > menu->getSpritePartition(7).getPosition().y + 0.01f) {
		throw std::runtime_error("Bottom button did not stay inside the center slice after dragging");
	}
}

void assetManagerPauseMenuButtonResizeTest() {
	// Setup
	AssetManager assets;
	auto menu = assets.createObject<BasicMenu>("PauseMenu");
	const sf::Vector2f expectedSize(800.f, 500.f);

	// Act
	menu->setSize(expectedSize);
	const sf::RectangleShape& first = menu->getSpritePartition(0);
	const sf::RectangleShape& last = menu->getSpritePartition(8);
	const sf::Vector2f actualSize(last.getPosition() + last.getSize() - first.getPosition());
	const sf::FloatRect bottom = static_cast<BasicButton&>(*menu->getButtons()[0]).getButtonShape().getGlobalBounds();
	const float lowerEdge = menu->getSpritePartition(7).getPosition().y;

	// Assert
	if (std::abs(actualSize.x - expectedSize.x) > 0.01f || std::abs(actualSize.y - expectedSize.y) > 0.01f ||
		std::abs(bottom.top + bottom.height - lowerEdge) > 0.01f) {
		throw std::runtime_error("Pause menu resize did not keep its button inside the center slice");
	}
}

void assetManagerCreatePauseMenuActionTest() {
	// Setup
	AssetManager assets;
	ObjectFactory::Context context;
	context.windowSize = { 1900, 1000 };
	bool invoked = false;
	context.actions["closeWindow"] = [&invoked]() { invoked = true; };
	auto menu = assets.createObject<BasicMenu>("PauseMenu", context);
	menu->setToggleMenuStatus(true);
	const sf::FloatRect bounds = menu->getCenterSprite().getGlobalBounds();
	const sf::Vector2i point(static_cast<int>(bounds.left + 5), static_cast<int>(bounds.top + 20));
	context.actions.clear();

	// Act
	const bool pressed = menu->handleButtonsPressed(point);

	// Assert
	if (!pressed || !invoked || menu->getButtons().size() != 2 || !menu->getToggleState()) {
		throw std::runtime_error("Created pause menu did not invoke the supplied action");
	}
}

void assetManagerPauseMenuCloseActionOverrideTest() {
	// Setup
	AssetManager assets;
	ObjectFactory::Context context;
	bool invoked = false;
	context.actions["closeMenu"] = [&invoked]() { invoked = true; };
	auto menu = assets.createObject<BasicMenu>("PauseMenu", context);
	menu->setToggleMenuStatus(true);
	const sf::FloatRect middle = menu->getCenterSprite().getGlobalBounds();
	const sf::Vector2i point(static_cast<int>(middle.left + middle.width / 2), static_cast<int>(middle.top + middle.height * 0.9f));

	// Act
	const bool pressed = menu->handleButtonsPressed(point);

	// Assert
	if (!pressed || !invoked || !menu->getToggleState()) {
		throw std::runtime_error("Supplied close-menu callback was not used");
	}
}

void assetManagerPauseMenuRequiredActionTest() {
	// Setup
	TemporaryFile definition;
	std::ifstream input("Assets/AssetConstruction/Menus/PauseMenu.txt");
	if (!input) {
		throw std::runtime_error("Could not read pause menu definition");
	}
	const std::string source((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
	std::string requiredDefinition = source;
	const std::string optional = "\"optionalAction\": true";
	const size_t position = requiredDefinition.find(optional);
	if (position == std::string::npos) {
		throw std::runtime_error("Optional action setting is missing");
	}
	requiredDefinition.replace(position, optional.size(), "\"optionalAction\": false");
	writeRegistry(definition.path, requiredDefinition);
	ObjectFactory::Context context;
	const bool expected = true;

	// Act
	const bool actual = TestExceptions::throwsException<std::runtime_error>([&]() {
		ObjectFactory::createBasicMenu(definition.path, context, "Assets/Registry/AssetRegistry.txt");
	});

	// Assert
	if (actual != expected) {
		throw std::runtime_error("Required missing button action should fail");
	}
}

void assetManagerCreateObjectErrorsTest() {
	// Setup
	TemporaryFile definition;
	TemporaryFile registry;
	writeRegistry(registry.path, "[objects]\nitem=" + definition.path + "\n");
	AssetManager assets(registry.path);
	ObjectFactory::Context context;
	context.windowSize = { 1900, 1000 };
	const std::vector<std::string> invalidDefinitions = {
		"{", "{\"formatVersion\":1.5,\"type\":\"BasicMenu\"}",
		"{\"formatVersion\":4294967297,\"type\":\"BasicMenu\"}",
		"{\"formatVersion\":2,\"type\":\"BasicMenu\"}",
		"{\"formatVersion\":1,\"type\":\"Unknown\"}",
		"{\"formatVersion\":1,\"type\":\"BasicMenu\",\"unknown\":true}"
	};

	// Act
	std::vector<bool> errors;
	errors.push_back(TestExceptions::throwsException<std::invalid_argument>([&]() { assets.createObject<BasicMenu>("missing", context); }));
	for (const std::string& content : invalidDefinitions) {
		writeRegistry(definition.path, content);
		errors.push_back(TestExceptions::throwsException<std::exception>([&]() { assets.createObject<BasicMenu>("item", context); }));
	}
	AssetManager defaults;
	errors.push_back(TestExceptions::throwsException<std::invalid_argument>([&]() { defaults.createObject<BasicButton>("PauseMenu", context); }));
	context.windowSize = { 100, 0 };
	errors.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { defaults.createObject<BasicMenu>("PauseMenu", context); }));
	context.windowSize = { 1900, 1000 };
	context.menuSize = { -1.f, 0.f };
	errors.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { defaults.createObject<BasicMenu>("PauseMenu", context); }));
	context.menuSize = {};
	context.actions["closeWindow"] = {};
	errors.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { defaults.createObject<BasicMenu>("PauseMenu", context); }));
	context.actions.clear();
	writeRegistry(registry.path, "[objects]\nitem=" + definition.path + ".missing\n");
	errors.push_back(TestExceptions::throwsException<std::runtime_error>([&]() { assets.createObject<BasicMenu>("item", context); }));
	writeRegistry(registry.path, "[objects]\nitem=Assets/AssetConstruction/Menus/PauseMenu.txt\n[textures]\nother=unused\n");
	errors.push_back(TestExceptions::throwsException<std::invalid_argument>([&]() { assets.createObject<BasicMenu>("item", context); }));

	// Assert
	for (bool error : errors) {
		if (!error) {
			throw std::runtime_error("Invalid object definition or request was accepted");
		}
	}
}
