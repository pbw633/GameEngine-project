#pragma once
#include <string>
#include "ButtonManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "TextureManager.h"

class AssetManager {
public:
	explicit AssetManager(std::string registryPath = "Assets/Registry/AssetRegistry.txt");
	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;
	AssetManager(AssetManager&&) = delete;
	AssetManager& operator=(AssetManager&&) = delete;

	void loadTexture(const std::string& name);
	void loadFont(const std::string& name);
	void loadSound(const std::string& name);
	void loadButton(const std::string& name);

	TextureManager& getTextureManager();
	const TextureManager& getTextureManager() const;
	FontManager& getFontManager();
	const FontManager& getFontManager() const;
	SoundManager& getSoundManager();
	const SoundManager& getSoundManager() const;
	ButtonManager& getButtonManager();
	const ButtonManager& getButtonManager() const;

	// Stop using managed resources before clearing or destroying the manager.
	void clear();

	static std::string getAssetPath(const std::string& registryPath,
		const std::string& section, const std::string& name);
	static BasicButtonDefinition getButtonDefinition(const std::string& registryPath,
		const std::string& name);

private:
	std::string registryPath;
	TextureManager textures;
	FontManager fonts;
	SoundManager sounds;
	ButtonManager buttons;
};

