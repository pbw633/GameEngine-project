#pragma once
#include <string>
#include "ButtonManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "TextureManager.h"

class AssetManager {
public:
	// ------------------- Initialization --------------
	// Uses the default registry unless another path is supplied.
	explicit AssetManager(std::string registryPath = "Assets/Registry/AssetRegistry.txt");
	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;
	AssetManager(AssetManager&&) = delete;
	AssetManager& operator=(AssetManager&&) = delete;

	// ------------------- Getters ---------------------
	// Access the owned managers and their loaded assets.
	TextureManager& getTextureManager();
	const TextureManager& getTextureManager() const;
	FontManager& getFontManager();
	const FontManager& getFontManager() const;
	SoundManager& getSoundManager();
	const SoundManager& getSoundManager() const;
	ButtonManager& getButtonManager();
	const ButtonManager& getButtonManager() const;

	// Read an asset path or button definition from the specified registry.
	static std::string getAssetPath(const std::string& registryPath,
		const std::string& section, const std::string& name);
	static BasicButtonDefinition getButtonDefinition(const std::string& registryPath,
		const std::string& name);

	// ------------------- Actions ---------------------
	// Load a named registry entry into the corresponding owned manager.
	void loadTexture(const std::string& name);
	void loadFont(const std::string& name);
	void loadSound(const std::string& name);
	void loadButton(const std::string& name);

	// Stop using managed resources before clearing or destroying the manager.
	void clear();

private:
	// ------------------- Variables -------------------
	std::string registryPath;
	TextureManager textures;
	FontManager fonts;
	SoundManager sounds;
	ButtonManager buttons;
};

