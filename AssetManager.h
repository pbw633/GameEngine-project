#pragma once
#include <map>
#include <string>
#include "ButtonManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "TextureManager.h"
#include "ObjectFactory.h"

// Loads named assets from a registry and stores them in dedicated managers.
// Provides access to textures, fonts, sounds, and button definitions.
class AssetManager {
public:
	// ------------------- Initialization --------------
	explicit AssetManager(std::string registryPath = "Assets/Registry/AssetRegistry.txt");
	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;
	AssetManager(AssetManager&&) = delete;
	AssetManager& operator=(AssetManager&&) = delete;

	// ------------------- Getters ---------------------
	TextureManager& getTextureManager();
	const TextureManager& getTextureManager() const;
	FontManager& getFontManager();
	const FontManager& getFontManager() const;
	SoundManager& getSoundManager();
	const SoundManager& getSoundManager() const;
	ButtonManager& getButtonManager();
	const ButtonManager& getButtonManager() const;

	static std::string getAssetPath(const std::string& registryPath,
		const std::string& section, const std::string& name);
	static BasicButtonDefinition getButtonDefinition(const std::string& registryPath,
		const std::string& name);

	// ------------------- Actions ---------------------
	void loadTexture(const std::string& name);
	void loadFont(const std::string& name);
	void loadSound(const std::string& name);
	void loadButton(const std::string& name);

	ObjectFactory& getObjectFactory();
	template <typename T>
	std::unique_ptr<T> createObject(const std::string& name, const ObjectFactory::Context& context = {}) const;

	void clear();

private:
	using Section = std::map<std::string, std::string>;
	using Registry = std::map<std::string, Section>;

	enum class ButtonField {
		Position,
		Size,
		Text,
		Font,
		Texture,
		TextSize,
		TextColor,
		ShapeColor,
		ShowButtonShape
	};

	// ------------------- Variables -------------------
	static const std::map<std::string, ButtonField> buttonFields;
	std::string registryPath;
	TextureManager textureManager;
	FontManager fontManager;
	SoundManager soundManager;
	ButtonManager buttonManager;
	ObjectFactory objectFactory;

	// ------------------- Registry helpers ------------
	static std::string trim(const std::string& text);
	static Registry readRegistry(const std::string& path);
	static const Section& getSection(const Registry& registry, const std::string& section);
	static const std::string& entry(const Registry& registry, const std::string& section, const std::string& name);
	template <typename T>
	static T number(const std::string& value, const std::string& field);
	static sf::Vector2f vector2(const std::string& value, const std::string& field);
	static sf::Color color(const std::string& value, const std::string& field);
};

template <typename T>
std::unique_ptr<T> AssetManager::createObject(const std::string& name, const ObjectFactory::Context& context) const {
	const std::string path = getAssetPath(registryPath, "objects", name);
	const std::string type = ObjectFactory::getDefinitionType(path);
	return objectFactory.createObject<T>(type, path, context);
}

