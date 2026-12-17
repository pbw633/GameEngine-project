#include "AssetManager.h"
#include "BasicMenu.h"
#include <cmath>
#include <fstream>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <utility>

const std::map<std::string, AssetManager::ButtonField> AssetManager::buttonFields = {
	{ "position", ButtonField::Position },
	{ "size", ButtonField::Size },
	{ "text", ButtonField::Text },
	{ "font", ButtonField::Font },
	{ "texture", ButtonField::Texture },
	{ "textSize", ButtonField::TextSize },
	{ "textColor", ButtonField::TextColor },
	{ "shapeColor", ButtonField::ShapeColor },
	{ "showButtonShape", ButtonField::ShowButtonShape }
};

// ------------------- Registry helpers ------------
// Removes leading and trailing whitespace from text.
std::string AssetManager::trim(const std::string& text) {
	const auto first = text.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) {
		return std::string();
	}
	return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

// Reads and validates the registry file's sections and entries.
AssetManager::Registry AssetManager::readRegistry(const std::string& path) {
	// Check input exists and is readable
	std::ifstream input(path);
	if (!input) {
		throw std::runtime_error("Asset registry could not be opened: " + path);
	}
	Registry registry;
	std::string section, line;
	int lineNumber = 0;
	while (std::getline(input, line)) {
		++lineNumber;
		line = trim(line);
		if (line.empty() || line[0] == '#') {
			continue;
		}
		const std::string context = path + ":" + std::to_string(lineNumber);
		if (line[0] == '[') {
			if (line.back() != ']') {
				throw std::runtime_error("Invalid registry section at " + context);
			}
			section = trim(line.substr(1, line.size() - 2));
			if (section != "textures" && section != "fonts" && section != "sounds" && section != "objects" &&
				(section.compare(0, 7, "button:") != 0 || trim(section.substr(7)).empty() || section.substr(7) != trim(section.substr(7)))) {
				throw std::runtime_error("Unknown registry section at " + context + ": " + section);
			}
			if (!registry.emplace(section, Section()).second) {
				throw std::runtime_error("Duplicate registry section at " + context + ": " + section);
			}
			continue;
		}
		const auto separator = line.find('=');
		if (section.empty() || separator == std::string::npos) {
			throw std::runtime_error("Expected name=value in a section at " + context);
		}
		const std::string key = trim(line.substr(0, separator));
		const std::string value = trim(line.substr(separator + 1));
		if (key.empty() || value.empty()) {
			throw std::runtime_error("Empty registry name or value at " + context);
		}
		if (!registry[section].emplace(key, value).second) {
			throw std::runtime_error("Duplicate registry name at " + context + ": " + key);
		}
	}
	if (input.bad()) {
		throw std::runtime_error("Error reading asset registry: " + path);
	}
	return registry;
}

// Finds a registry section or throws if it is missing.
const AssetManager::Section& AssetManager::getSection(const Registry& registry, const std::string& section) {
	auto group = registry.find(section);
	if (group == registry.end()) {
		throw std::runtime_error("Asset registry section missing: " + section);
	}
	return group->second;
}

// Finds a named entry in a registry section.
const std::string& AssetManager::entry(const Registry& registry, const std::string& section, const std::string& name) {
	if (name.empty()) {
		throw std::invalid_argument("Asset name cannot be empty");
	}
	const Section& group = getSection(registry, section);
	auto item = group.find(name);
	if (item == group.end()) {
		throw std::invalid_argument("Asset not found in " + section + ": " + name);
	}
	return item->second;
}

// Parses a number from a button field value.
template <typename T>
T AssetManager::number(const std::string& value, const std::string& field) {
	std::istringstream input(value);
	input.imbue(std::locale::classic());
	T result;
	if (!(input >> result) || !(input >> std::ws).eof()) {
		throw std::runtime_error("Invalid number for button " + field + ": " + value);
	}
	return result;
}

// Parses two comma-separated finite numbers as a vector.
sf::Vector2f AssetManager::vector2(const std::string& value, const std::string& field) {
	const auto separator = value.find(',');
	if (separator == std::string::npos) {
		throw std::runtime_error("Button " + field + " requires two comma-separated numbers");
	}
	float x = number<float>(trim(value.substr(0, separator)), field);
	float y = number<float>(trim(value.substr(separator + 1)), field);
	if (!std::isfinite(x) || !std::isfinite(y)) {
		throw std::runtime_error("Button " + field + " must be finite");
	}
	return sf::Vector2f(x, y);
}

// Parses four comma-separated RGBA color channels.
sf::Color AssetManager::color(const std::string& value, const std::string& field) {
	std::istringstream input(value);
	input.imbue(std::locale::classic());
	int channels[4];
	char separator;
	for (int i = 0; i < 4; ++i) {
		if (!(input >> channels[i]) || channels[i] < 0 || channels[i] > 255 ||
			(i < 3 && (!(input >> separator) || separator != ','))) {
			throw std::runtime_error("Button " + field + " requires four RGBA integers from 0 to 255");
		}
	}
	if (!(input >> std::ws).eof()) {
		throw std::runtime_error("Invalid button color: " + field);
	}
	return sf::Color(static_cast<sf::Uint8>(channels[0]), static_cast<sf::Uint8>(channels[1]),
		static_cast<sf::Uint8>(channels[2]), static_cast<sf::Uint8>(channels[3]));
}

// ------------------- Initialization --------------
AssetManager::AssetManager(std::string registryPath) : registryPath(std::move(registryPath)) {
	if (this->registryPath.empty()) {
		throw std::invalid_argument("AssetManager::AssetManager:: Registry path cannot be empty");
	}
	const std::string path = this->registryPath;
	objectFactory.registerType<BasicMenu>("BasicMenu", [path](const std::string& definitionPath, const ObjectFactory::Context& context) {
		return ObjectFactory::createBasicMenu(definitionPath, context, path);
	});
}

// ------------------- Getters ---------------------
TextureManager& AssetManager::getTextureManager() {
	return textureManager;
}

const TextureManager& AssetManager::getTextureManager() const {
	return textureManager;
}

FontManager& AssetManager::getFontManager() {
	return fontManager;
}

const FontManager& AssetManager::getFontManager() const {
	return fontManager;
}

SoundManager& AssetManager::getSoundManager() {
	return soundManager;
}

const SoundManager& AssetManager::getSoundManager() const {
	return soundManager;
}

ObjectFactory& AssetManager::getObjectFactory() {
	return objectFactory;
}

ButtonManager& AssetManager::getButtonManager() {
	return buttonManager;
}

const ButtonManager& AssetManager::getButtonManager() const {
	return buttonManager;
}

// Reads a named asset path from a registry section.
std::string AssetManager::getAssetPath(const std::string& registryPath,
	const std::string& section, const std::string& name) {
	return entry(readRegistry(registryPath), section, name);
}

// Reads and parses a named button definition from the registry.
BasicButtonDefinition AssetManager::getButtonDefinition(const std::string& registryPath,
	const std::string& name) {
	if (name.empty()) {
		throw std::invalid_argument("Button name cannot be empty");
	}
	const Registry registry = readRegistry(registryPath);
	const auto button = registry.find("button:" + name);
	if (button == registry.end()) {
		throw std::invalid_argument("Button not found: " + name);
	}
	const Section& fields = button->second;
	if (fields.find("position") == fields.end() || fields.find("size") == fields.end()) {
		throw std::runtime_error("Button " + name + " requires position and size");
	}
	BasicButtonDefinition definition;
	for (const auto& field : fields) {
		const std::string& key = field.first;
		const std::string& value = field.second;
		const auto buttonField = buttonFields.find(key);
		if (buttonField == buttonFields.end()) {
			throw std::runtime_error("Unknown field in button " + name + ": " + key);
		}

		switch (buttonField->second) {
		case ButtonField::Position:
			definition.position = vector2(value, key);
			break;
		case ButtonField::Size:
			definition.size = vector2(value, key);
			break;
		case ButtonField::Text:
			definition.text = value;
			break;
		case ButtonField::Font:
			definition.fontLocation = entry(registry, "fonts", value);
			break;
		case ButtonField::Texture:
			definition.textureLocation = entry(registry, "textures", value);
			break;
		case ButtonField::TextSize:
			definition.textSize = number<int>(value, key);
			break;
		case ButtonField::TextColor:
			definition.textColor = color(value, key);
			break;
		case ButtonField::ShapeColor:
			definition.shapeColor = color(value, key);
			break;
		case ButtonField::ShowButtonShape:
			if (value == "true") {
				definition.showButtonShape = true;
			}
			else if (value == "false") {
				definition.showButtonShape = false;
			}
			else {
				throw std::runtime_error("Button showButtonShape must be true or false");
			}
			break;
		}
	}
	return definition;
}

// ------------------- Actions ---------------------
void AssetManager::loadTexture(const std::string& name) {
	textureManager.loadTextureFromRegistry(name, registryPath);
}

void AssetManager::loadFont(const std::string& name) {
	fontManager.loadFontFromRegistry(name, registryPath);
}

void AssetManager::loadSound(const std::string& name) {
	soundManager.loadSoundFromRegistry(name, registryPath);
}

void AssetManager::loadButton(const std::string& name) {
	buttonManager.loadButtonFromRegistry(name, registryPath);
}

// Clears all managed assets. Stop using them before clearing or destroying the manager.
void AssetManager::clear() {
	buttonManager.clear();
	soundManager.clear();
	fontManager.clear();
	textureManager.clear();
}
