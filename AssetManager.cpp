#include "AssetManager.h"
#include <cmath>
#include <fstream>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
using Section = std::map<std::string, std::string>;
using Registry = std::map<std::string, Section>;

std::string trim(const std::string& text) {
	const auto first = text.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) return std::string();
	return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

Registry readRegistry(const std::string& path) {
	std::ifstream input(path);
	if (!input) throw std::runtime_error("Asset registry could not be opened: " + path);
	Registry registry;
	std::string section, line;
	int lineNumber = 0;
	while (std::getline(input, line)) {
		++lineNumber;
		line = trim(line);
		if (line.empty() || line[0] == '#') continue;
		const std::string context = path + ":" + std::to_string(lineNumber);
		if (line[0] == '[') {
			if (line.back() != ']') throw std::runtime_error("Invalid registry section at " + context);
			section = trim(line.substr(1, line.size() - 2));
			if (section != "textures" && section != "fonts" && section != "sounds" &&
				(section.compare(0, 7, "button:") != 0 || trim(section.substr(7)).empty() || section.substr(7) != trim(section.substr(7)))) {
				throw std::runtime_error("Unknown registry section at " + context + ": " + section);
			}
			if (!registry.emplace(section, Section()).second) throw std::runtime_error("Duplicate registry section at " + context + ": " + section);
			continue;
		}
		const auto separator = line.find('=');
		if (section.empty() || separator == std::string::npos) throw std::runtime_error("Expected name=value in a section at " + context);
		const std::string key = trim(line.substr(0, separator));
		const std::string value = trim(line.substr(separator + 1));
		if (key.empty() || value.empty()) throw std::runtime_error("Empty registry name or value at " + context);
		if (!registry[section].emplace(key, value).second) throw std::runtime_error("Duplicate registry name at " + context + ": " + key);
	}
	if (input.bad()) throw std::runtime_error("Error reading asset registry: " + path);
	return registry;
}

const Section& getSection(const Registry& registry, const std::string& section) {
	auto group = registry.find(section);
	if (group == registry.end()) throw std::runtime_error("Asset registry section missing: " + section);
	return group->second;
}

const std::string& entry(const Registry& registry, const std::string& section, const std::string& name) {
	if (name.empty()) throw std::invalid_argument("Asset name cannot be empty");
	const Section& group = getSection(registry, section);
	auto item = group.find(name);
	if (item == group.end()) throw std::invalid_argument("Asset not found in " + section + ": " + name);
	return item->second;
}

template <typename T>
T number(const std::string& value, const std::string& field) {
	std::istringstream input(value);
	input.imbue(std::locale::classic());
	T result;
	if (!(input >> result) || !(input >> std::ws).eof()) throw std::runtime_error("Invalid number for button " + field + ": " + value);
	return result;
}

sf::Vector2f vector2(const std::string& value, const std::string& field) {
	const auto separator = value.find(',');
	if (separator == std::string::npos) throw std::runtime_error("Button " + field + " requires two comma-separated numbers");
	float x = number<float>(trim(value.substr(0, separator)), field);
	float y = number<float>(trim(value.substr(separator + 1)), field);
	if (!std::isfinite(x) || !std::isfinite(y)) throw std::runtime_error("Button " + field + " must be finite");
	return sf::Vector2f(x, y);
}

sf::Color color(const std::string& value, const std::string& field) {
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
	if (!(input >> std::ws).eof()) throw std::runtime_error("Invalid button color: " + field);
	return sf::Color(static_cast<sf::Uint8>(channels[0]), static_cast<sf::Uint8>(channels[1]),
		static_cast<sf::Uint8>(channels[2]), static_cast<sf::Uint8>(channels[3]));
}
}

AssetManager::AssetManager(std::string registryPath) : registryPath(std::move(registryPath)) {
	if (this->registryPath.empty()) throw std::invalid_argument("AssetManager::AssetManager:: Registry path cannot be empty");
}

void AssetManager::loadTexture(const std::string& name) {
	textures.loadTextureFromRegistry(name, registryPath);
}

void AssetManager::loadFont(const std::string& name) {
	fonts.loadFontFromRegistry(name, registryPath);
}

void AssetManager::loadSound(const std::string& name) {
	sounds.loadSoundFromRegistry(name, registryPath);
}

void AssetManager::loadButton(const std::string& name) {
	buttons.loadButtonFromRegistry(name, registryPath);
}

TextureManager& AssetManager::getTextureManager() { return textures; }
const TextureManager& AssetManager::getTextureManager() const { return textures; }
FontManager& AssetManager::getFontManager() { return fonts; }
const FontManager& AssetManager::getFontManager() const { return fonts; }
SoundManager& AssetManager::getSoundManager() { return sounds; }
const SoundManager& AssetManager::getSoundManager() const { return sounds; }
ButtonManager& AssetManager::getButtonManager() { return buttons; }
const ButtonManager& AssetManager::getButtonManager() const { return buttons; }

void AssetManager::clear() {
	buttons.clear();
	sounds.clear();
	fonts.clear();
	textures.clear();
}

std::string AssetManager::getAssetPath(const std::string& registryPath,
	const std::string& section, const std::string& name) {
	return entry(readRegistry(registryPath), section, name);
}

BasicButtonDefinition AssetManager::getButtonDefinition(const std::string& registryPath,
	const std::string& name) {
	if (name.empty()) throw std::invalid_argument("Button name cannot be empty");
	const Registry registry = readRegistry(registryPath);
	const auto button = registry.find("button:" + name);
	if (button == registry.end()) throw std::invalid_argument("Button not found: " + name);
	const Section& fields = button->second;
	if (fields.find("position") == fields.end() || fields.find("size") == fields.end()) {
		throw std::runtime_error("Button " + name + " requires position and size");
	}
	BasicButtonDefinition definition;
	for (const auto& field : fields) {
		const std::string& key = field.first;
		const std::string& value = field.second;
		if (key == "position") definition.position = vector2(value, key);
		else if (key == "size") definition.size = vector2(value, key);
		else if (key == "text") definition.text = value;
		else if (key == "font") definition.fontLocation = entry(registry, "fonts", value);
		else if (key == "texture") definition.textureLocation = entry(registry, "textures", value);
		else if (key == "textSize") definition.textSize = number<int>(value, key);
		else if (key == "textColor") definition.textColor = color(value, key);
		else if (key == "shapeColor") definition.shapeColor = color(value, key);
		else if (key == "showButtonShape") {
			if (value == "true") definition.showButtonShape = true;
			else if (value == "false") definition.showButtonShape = false;
			else throw std::runtime_error("Button showButtonShape must be true or false");
		} else throw std::runtime_error("Unknown field in button " + name + ": " + key);
	}
	return definition;
}
