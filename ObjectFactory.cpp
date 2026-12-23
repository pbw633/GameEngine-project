#include "ObjectFactory.h"
#include "AssetManager.h"
#include "BasicMenu.h"
#include "packages\nlohmann.json.3.11.3\build\native\include\nlohmann\json.hpp"
#include <cmath>
#include <fstream>
#include <initializer_list>
#include <limits>

using ObjectJson = nlohmann::json;

class ObjectFactory::DefinitionReader {
public:
	static ObjectJson readObjectDefinition(const std::string& path);
	static void checkFields(const ObjectJson& object, std::initializer_list<const char*> names);
	static sf::Vector2f readVector(const ObjectJson& value);
	static int readInteger(const ObjectJson& value);
	static std::string resourcePath(const ObjectJson& reference, const std::string& section, const std::string& registryPath);
};

// Reads a JSON object definition and reports its file on failure.
ObjectJson ObjectFactory::DefinitionReader::readObjectDefinition(const std::string& path) {
	std::ifstream input(path);
	if (!input) {
		throw std::runtime_error("ObjectFactory: Cannot open definition: " + path);
	}
	try {
		ObjectJson definition = ObjectJson::parse(input);
		if (input.bad()) {
			throw std::runtime_error("ObjectFactory: Cannot read definition: " + path);
		}
		return definition;
	}
	catch (const ObjectJson::exception& error) {
		throw std::runtime_error("ObjectFactory: Invalid definition " + path + ": " + error.what());
	}
}

// Rejects unrecognized fields rather than silently ignoring them.
void ObjectFactory::DefinitionReader::checkFields(const ObjectJson& object, std::initializer_list<const char*> names) {
	if (!object.is_object()) {
		throw std::runtime_error("ObjectFactory: Expected an object in definition");
	}
	for (auto field = object.begin(); field != object.end(); ++field) {
		bool known = false;
		for (const char* name : names) {
			if (field.key() == name) {
				known = true;
				break;
			}
		}
		if (!known) {
			throw std::runtime_error("ObjectFactory: Unknown field: " + field.key());
		}
	}
}

// Reads a pair of finite numbers used for layout.
sf::Vector2f ObjectFactory::DefinitionReader::readVector(const ObjectJson& value) {
	if (!value.is_array() || value.size() != 2 || !value[0].is_number() || !value[1].is_number()) {
		throw std::runtime_error("ObjectFactory: Expected two numbers");
	}
	const sf::Vector2f result(value[0].get<float>(), value[1].get<float>());
	if (!std::isfinite(result.x) || !std::isfinite(result.y)) {
		throw std::runtime_error("ObjectFactory: Layout values must be finite");
	}
	return result;
}

// Reads an integer without accepting fractional or out-of-range values.
int ObjectFactory::DefinitionReader::readInteger(const ObjectJson& value) {
	if (value.is_number_unsigned()) {
		const auto number = value.get<unsigned long long>();
		if (number <= static_cast<unsigned long long>(std::numeric_limits<int>::max())) {
			return static_cast<int>(number);
		}
	}
	else if (value.is_number_integer()) {
		const auto number = value.get<long long>();
		if (number >= std::numeric_limits<int>::min() && number <= std::numeric_limits<int>::max()) {
			return static_cast<int>(number);
		}
	}
	throw std::runtime_error("ObjectFactory: Expected an integer in range");
}

// Resolves a named resource from the expected registry section.
std::string ObjectFactory::DefinitionReader::resourcePath(const ObjectJson& reference, const std::string& section, const std::string& registryPath) {
	checkFields(reference, { "registrySection", "name" });
	if (reference.at("registrySection").get<std::string>() != section) {
		throw std::runtime_error("ObjectFactory: Wrong registry section for " + section);
	}
	return AssetManager::getAssetPath(registryPath, section, reference.at("name").get<std::string>());
}

// Reads the type from a versioned object definition.
std::string ObjectFactory::getDefinitionType(const std::string& definitionPath) {
	const ObjectJson definition = DefinitionReader::readObjectDefinition(definitionPath);
	try {
		if (DefinitionReader::readInteger(definition.at("formatVersion")) != 1) {
			throw std::runtime_error("ObjectFactory: Unsupported definition version: " + definitionPath);
		}
		const std::string type = definition.at("type").get<std::string>();
		if (type.empty()) {
			throw std::runtime_error("ObjectFactory: Object type cannot be empty: " + definitionPath);
		}
		return type;
	}
	catch (const ObjectJson::exception& error) {
		throw std::runtime_error("ObjectFactory: Invalid definition " + definitionPath + ": " + error.what());
	}
}

// Builds a menu and its buttons from a definition and Game-supplied context.
std::unique_ptr<BasicMenu> ObjectFactory::createBasicMenu(const std::string& definitionPath, const Context& context, const std::string& registryPath) {
	const ObjectJson definition = DefinitionReader::readObjectDefinition(definitionPath);
	try {
		DefinitionReader::checkFields(definition, { "formatVersion", "id", "type", "properties", "children" });
		if (DefinitionReader::readInteger(definition.at("formatVersion")) != 1 || definition.at("type").get<std::string>() != "BasicMenu") {
			throw std::runtime_error("ObjectFactory: Expected a version 1 BasicMenu definition");
		}
		if (definition.at("id").get<std::string>().empty()) {
			throw std::runtime_error("ObjectFactory: Menu id is required");
		}
		const auto& properties = definition.at("properties");
		DefinitionReader::checkFields(properties, { "texture", "partitionX", "partitionY", "position", "initiallyOpen", "size", "defaultWindowSize" });
		sf::Vector2f windowSize(static_cast<float>(context.windowSize.x), static_cast<float>(context.windowSize.y));
		if (context.windowSize.x == 0 && context.windowSize.y == 0 && properties.contains("defaultWindowSize")) {
			windowSize = DefinitionReader::readVector(properties.at("defaultWindowSize"));
		}
		if (windowSize.x <= 0.f || windowSize.y <= 0.f) {
			throw std::runtime_error("ObjectFactory: Menu requires a positive window size");
		}
		const auto& position = properties.at("position");
		DefinitionReader::checkFields(position, { "relativeTo", "anchor" });
		if (position.at("relativeTo").get<std::string>() != "window") {
			throw std::runtime_error("ObjectFactory: Menu position must be relative to window");
		}
		const sf::Vector2f anchor = DefinitionReader::readVector(position.at("anchor"));
		const sf::Vector2f menuPosition(windowSize.x * anchor.x, windowSize.y * anchor.y);
		if (!std::isfinite(menuPosition.x) || !std::isfinite(menuPosition.y)) {
			throw std::runtime_error("ObjectFactory: Menu position must be finite");
		}
		auto menu = std::make_unique<BasicMenu>();
		menu->initTexture(DefinitionReader::resourcePath(properties.at("texture"), "textures", registryPath));
		menu->initPartition(DefinitionReader::readVector(properties.at("partitionX")), DefinitionReader::readVector(properties.at("partitionY")));
		menu->initSprites();
		menu->initSpriteOffsets();
		if (!std::isfinite(context.menuSize.x) || !std::isfinite(context.menuSize.y) ||
			context.menuSize.x < 0.f || context.menuSize.y < 0.f) {
			throw std::runtime_error("ObjectFactory: Menu size overrides must be nonnegative and finite");
		}
		if (properties.contains("size") || context.menuSize.x > 0.f || context.menuSize.y > 0.f) {
			sf::Vector2f resolvedSize(menu->getTextureWidth(), menu->getTextureHeight());
			if (properties.contains("size")) {
				const auto& menuSize = properties.at("size");
				DefinitionReader::checkFields(menuSize, { "relativeTo", "scale" });
				if (menuSize.at("relativeTo").get<std::string>() != "window") {
					throw std::runtime_error("ObjectFactory: Menu size must be relative to window");
				}
				const sf::Vector2f scale = DefinitionReader::readVector(menuSize.at("scale"));
				resolvedSize = sf::Vector2f(windowSize.x * scale.x, windowSize.y * scale.y);
			}
			if (context.menuSize.x > 0.f) {
				resolvedSize.x = context.menuSize.x;
			}
			if (context.menuSize.y > 0.f) {
				resolvedSize.y = context.menuSize.y;
			}
			menu->setSize(resolvedSize);
		}
		menu->setMenuPosition(menuPosition);
		menu->setToggleMenuStatus(properties.at("initiallyOpen").get<bool>());

		const auto& children = definition.at("children");
		if (!children.is_array()) {
			throw std::runtime_error("ObjectFactory: Menu children must be an array");
		}
		for (const auto& child : children) {
			DefinitionReader::checkFields(child, { "id", "type", "properties", "actions", "optionalAction" });
			if (child.at("id").get<std::string>().empty() || child.at("type").get<std::string>() != "BasicButton") {
				throw std::runtime_error("ObjectFactory: Expected a named BasicButton child");
			}
			const auto& actions = child.at("actions");
			DefinitionReader::checkFields(actions, { "pressed" });
			const std::string actionName = actions.at("pressed").get<std::string>();
			if (actionName.empty()) {
				throw std::runtime_error("ObjectFactory: Button action cannot be empty");
			}
			const bool optionalAction = child.contains("optionalAction") && child.at("optionalAction").get<bool>();
			const auto action = context.actions.find(actionName);
			if (action == context.actions.end() && optionalAction && actionName != "closeMenu") {
				continue;
			}
			const auto& buttonProperties = child.at("properties");
			DefinitionReader::checkFields(buttonProperties, { "position", "size", "text", "font", "textSize", "textColor", "showButtonShape" });
			const auto& buttonPosition = buttonProperties.at("position");
			const auto& buttonSize = buttonProperties.at("size");
			DefinitionReader::checkFields(buttonPosition, { "relativeTo", "anchor", "selfAnchor" });
			DefinitionReader::checkFields(buttonSize, { "relativeTo", "scale" });
			if (buttonPosition.at("relativeTo").get<std::string>() != "parent.centerSprite" ||
				buttonSize.at("relativeTo").get<std::string>() != "parent.centerSprite") {
				throw std::runtime_error("ObjectFactory: Button layout must be relative to parent.centerSprite");
			}
			const sf::FloatRect bounds = menu->getCenterSprite().getGlobalBounds();
			const sf::Vector2f scale = DefinitionReader::readVector(buttonSize.at("scale"));
			const sf::Vector2f buttonAnchor = DefinitionReader::readVector(buttonPosition.at("anchor"));
			const sf::Vector2f selfAnchor = DefinitionReader::readVector(buttonPosition.at("selfAnchor"));
			const sf::Vector2f size(bounds.width * scale.x, bounds.height * scale.y);
			if (size.x <= 0.f || size.y <= 0.f || !std::isfinite(size.x) || !std::isfinite(size.y)) {
				throw std::runtime_error("ObjectFactory: Button size must be positive and finite");
			}
			const sf::Vector2f location(bounds.left + bounds.width * buttonAnchor.x - size.x * selfAnchor.x,
				bounds.top + bounds.height * buttonAnchor.y - size.y * selfAnchor.y);
			if (!std::isfinite(location.x) || !std::isfinite(location.y)) {
				throw std::runtime_error("ObjectFactory: Button position must be finite");
			}
			auto button = std::make_unique<BasicButton>(location.x, location.y, size.x, size.y);
			button->initFont(DefinitionReader::resourcePath(buttonProperties.at("font"), "fonts", registryPath));
			button->initText(buttonProperties.at("text").get<std::string>());
			button->initTextSize(DefinitionReader::readInteger(buttonProperties.at("textSize")));
			const auto& channels = buttonProperties.at("textColor");
			if (!channels.is_array() || channels.size() != 4) {
				throw std::runtime_error("ObjectFactory: Text color requires four RGBA channels");
			}
			int rgba[4];
			for (int i = 0; i < 4; ++i) {
				rgba[i] = DefinitionReader::readInteger(channels[i]);
				if (rgba[i] < 0 || rgba[i] > 255) {
					throw std::runtime_error("ObjectFactory: Color channels must be integers from 0 to 255");
				}
			}
			button->initTextColor(sf::Color(rgba[0], rgba[1], rgba[2], rgba[3]));
			button->setShowButtonStatus(buttonProperties.at("showButtonShape").get<bool>());
			button->setPosition(location);
			if (action != context.actions.end()) {
				if (!action->second) {
					throw std::runtime_error("ObjectFactory: Empty action: " + actionName);
				}
				button->setButtonMethod(action->second);
			}
			else if (actionName == "closeMenu") {
				BasicMenu* target = menu.get();
				button->setButtonMethod([target]() {
					if (target->getToggleState()) {
						target->toggleMenuStatus();
					}
				});
			}
			else {
				throw std::runtime_error("ObjectFactory: Missing action: " + actionName);
			}
			menu->addAnchoredButton(std::move(button), buttonAnchor, selfAnchor, scale);
		}
		return menu;
	}
	catch (const ObjectJson::exception& error) {
		throw std::runtime_error("ObjectFactory: Invalid definition " + definitionPath + ": " + error.what());
	}
}

// Registers one constructor for an object type, rejecting duplicates.
void ObjectFactory::addConstructor(const std::string& type, std::unique_ptr<ConstructorBase> constructor) {
	if (type.empty()) {
		throw std::invalid_argument("ObjectFactory: Type cannot be empty");
	}
	if (!constructors.emplace(type, std::move(constructor)).second) {
		throw std::invalid_argument("ObjectFactory: Type already registered: " + type);
	}
}

// Finds the constructor and checks that its object type matches the requested type.
const ObjectFactory::ConstructorBase& ObjectFactory::findConstructor(const std::string& type, const std::type_info& requestedType) const {
	const auto constructor = constructors.find(type);
	if (constructor == constructors.end()) {
		throw std::invalid_argument("ObjectFactory: Unknown object type: " + type);
	}
	if (constructor->second->objectType() != requestedType) {
		throw std::invalid_argument("ObjectFactory: Requested object type does not match: " + type);
	}
	return *constructor->second;
}
