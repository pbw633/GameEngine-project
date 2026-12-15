#pragma once
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "BasicButton.h"

// A reusable description; position is the upper-left corner of the button.
struct BasicButtonDefinition {
	sf::Vector2f position = sf::Vector2f(0.f, 0.f);
	sf::Vector2f size = sf::Vector2f(0.f, 0.f);
	std::string text;
	std::string fontLocation;
	int textSize = 20;
	sf::Color textColor = sf::Color::Black;
	std::string textureLocation;
	sf::Color shapeColor = sf::Color::White;
	bool showButtonShape = false; // A textured shape is always shown.
};

class ButtonManager {
public:
	// ------------------- Getters ---------------------
	// References to definitions can be invalidated when the manager is modified.
	const BasicButtonDefinition& getButtonDefinition(const std::string& buttonName) const;
	const std::vector<std::pair<std::string, BasicButtonDefinition>>& getButtonDefinitions() const;

	// ------------------- Adders ----------------------
	void addButtonDefinition(const std::string& buttonName, const BasicButtonDefinition& definition);
	void loadButtonFromRegistry(const std::string& buttonName,
		const std::string& registryPath = "Assets/Registry/AssetRegistry.txt");

	// ------------------- Actions ---------------------
	bool containsButton(const std::string& buttonName) const;
	void removeButton(const std::string& buttonName);
	void clear();

	// Each call creates an independent button; callbacks are supplied by the caller.
	std::unique_ptr<BasicButton> createButton(const std::string& buttonName,
		std::function<void()> method = std::function<void()>()) const;

private:
	// ------------------- Variables --------------------
	std::vector<std::pair<std::string, BasicButtonDefinition>> buttonDefinitions;
};
