#include "ButtonManager.h"
#include "AssetManager.h"
#include <cmath>
#include <stdexcept>

// ------------------- Getters ---------------------
const BasicButtonDefinition& ButtonManager::getButtonDefinition(const std::string& buttonName) const {
	for (const auto& button : this->buttonDefinitions) {
		if (button.first == buttonName) {
			return button.second;
		}
	}
	throw std::invalid_argument("ButtonManager::getButtonDefinition:: No button with specified name");
}

const std::vector<std::pair<std::string, BasicButtonDefinition>>& ButtonManager::getButtonDefinitions() const {
	return this->buttonDefinitions;
}

// ------------------- Adders ----------------------
void ButtonManager::addButtonDefinition(const std::string& buttonName, const BasicButtonDefinition& definition) {
	if (buttonName.empty()) {
		throw std::invalid_argument("ButtonManager::addButtonDefinition:: Button name cannot be empty");
	}
	if (this->containsButton(buttonName)) {
		throw std::invalid_argument("ButtonManager::addButtonDefinition:: Button with specified name already exists");
	}
	if (!std::isfinite(definition.position.x) || !std::isfinite(definition.position.y) ||
		!std::isfinite(definition.size.x) || !std::isfinite(definition.size.y) ||
		definition.size.x <= 0.f || definition.size.y <= 0.f) {
		throw std::invalid_argument("ButtonManager::addButtonDefinition:: Position and positive size must be finite");
	}
	if (definition.textSize <= 0) {
		throw std::invalid_argument("ButtonManager::addButtonDefinition:: Text size must be positive");
	}
	if (!definition.text.empty() && definition.fontLocation.empty()) {
		throw std::invalid_argument("ButtonManager::addButtonDefinition:: Text requires a font location");
	}
	this->buttonDefinitions.emplace_back(buttonName, definition);
}

void ButtonManager::loadButtonFromRegistry(const std::string& buttonName, const std::string& registryPath) {
	addButtonDefinition(buttonName, AssetManager::getButtonDefinition(registryPath, buttonName));
}

// ------------------- Actions ---------------------
bool ButtonManager::containsButton(const std::string& buttonName) const {
	for (const auto& button : this->buttonDefinitions) {
		if (button.first == buttonName) {
			return true;
		}
	}
	return false;
}

void ButtonManager::removeButton(const std::string& buttonName) {
	for (auto it = this->buttonDefinitions.begin(); it != this->buttonDefinitions.end(); ++it) {
		if (it->first == buttonName) {
			this->buttonDefinitions.erase(it);
			return;
		}
	}
	throw std::invalid_argument("ButtonManager::removeButton:: No button with specified name");
}

void ButtonManager::clear() {
	this->buttonDefinitions.clear();
}

std::unique_ptr<BasicButton> ButtonManager::createButton(const std::string& buttonName,
	std::function<void()> method) const {
	const BasicButtonDefinition& definition = this->getButtonDefinition(buttonName);
	auto button = std::make_unique<BasicButton>(definition.position.x, definition.position.y,
		definition.size.x, definition.size.y);

	if (!definition.fontLocation.empty()) {
		button->initFont(definition.fontLocation);
	}
	button->initText(definition.text);
	button->initTextSize(definition.textSize);
	button->initTextColor(definition.textColor);
	button->setPosition(definition.position);
	button->setButtonMethod(std::move(method));
	button->getButtonShape().setFillColor(definition.shapeColor);

	if (!definition.textureLocation.empty()) {
		button->initTexture(definition.textureLocation);
		button->getButtonShape().setTexture(&button->getTexture(), true);
	}
	button->setShowButtonStatus(definition.showButtonShape || !definition.textureLocation.empty());
	return button;
}
