#include "BasicMenuTests.h"

void getBasicMenuCenterTest() {
	// Setup
	BasicMenu basicMenu;
	sf::Vector2f center = sf::Vector2f(200, 200);
	basicMenu.initBasicMenuByRectangleShape(center, 100, 200);

	// Act
	sf::Vector2f returnedCenter = basicMenu.getCenter();

	// Assert
	if (returnedCenter.x != center.x || returnedCenter.y != center.y) {
		throw std::runtime_error("BasicMenuTest: Center is not at the expected position");
	}
}

namespace {
	struct ButtonPressTestCase {
		const char* description;
		bool menuOpen;
		sf::Vector2i mousePos;
		bool expectedHandled;
		int expectedFirstPresses;
		int expectedSecondPresses;
	};

	const std::vector<ButtonPressTestCase> buttonPressTestCases = {
		{ "initially closed, first button", false, sf::Vector2i(90, 100), false, 0, 0 },
		{ "initially closed, second button", false, sf::Vector2i(110, 100), false, 0, 0 },
		{ "closed, menu background", false, sf::Vector2i(100, 120), false, 0, 0 },
		{ "closed, outside menu", false, sf::Vector2i(0, 0), false, 0, 0 },
		{ "open, first button", true, sf::Vector2i(90, 100), true, 1, 0 },
		{ "open, second button", true, sf::Vector2i(110, 100), true, 1, 1 },
		{ "closed again, first button", false, sf::Vector2i(90, 100), false, 1, 1 },
		{ "closed again, second button", false, sf::Vector2i(110, 100), false, 1, 1 },
		{ "reopened, first button", true, sf::Vector2i(90, 100), true, 2, 1 }
	};

	struct ButtonPressResult {
		bool handled;
		int firstPresses;
		int secondPresses;
	};
}

void basicMenuButtonPressTest() {
	// Setup
	int firstButtonPresses = 0;
	int secondButtonPresses = 0;
	BasicMenu basicMenu;
	if (!basicMenu.getTexture().create(100, 100)) {
		throw std::runtime_error("BasicMenuTest: Could not create menu texture");
	}
	basicMenu.initPartition(sf::Vector2f(0.2f, 0.8f), sf::Vector2f(0.2f, 0.8f));
	basicMenu.initSprites();
	basicMenu.initSpriteOffsets();
	basicMenu.setPosition(100, 100);

	basicMenu.addButton(std::make_unique<BasicButton>(90, 100, 10, 10));
	basicMenu.addButton(std::make_unique<BasicButton>(110, 100, 10, 10));
	basicMenu.setButtonMethod([&firstButtonPresses]() { firstButtonPresses++; }, 0);
	basicMenu.setButtonMethod([&secondButtonPresses]() { secondButtonPresses++; }, 1);

	// Act
	std::vector<ButtonPressResult> results;
	for (const ButtonPressTestCase& testCase : buttonPressTestCases) {
		if (basicMenu.getToggleState() != testCase.menuOpen) {
			basicMenu.toggleMenuStatus();
		}
		bool handled = basicMenu.handleButtonsPressed(testCase.mousePos);
		results.push_back({ handled, firstButtonPresses, secondButtonPresses });
	}

	// Assert
	for (size_t i = 0; i < buttonPressTestCases.size(); i++) {
		const ButtonPressTestCase& testCase = buttonPressTestCases[i];
		const ButtonPressResult& result = results[i];
		if (result.handled != testCase.expectedHandled ||
			result.firstPresses != testCase.expectedFirstPresses ||
			result.secondPresses != testCase.expectedSecondPresses) {
			throw std::runtime_error(std::string("BasicMenuTest: Unexpected button handling: ") + testCase.description);
		}
	}
}