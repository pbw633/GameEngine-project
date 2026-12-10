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

namespace {
	struct ResizeCase {
		int edge;
		bool horizontal;
		int inwardDirection;
	};
	struct ResizeStep {
		int inwardDistance;
		float expectedDimension;
		float minimumDimension;
		float maximumDimension;
		bool edgeMustStay;
	};
	struct ResizeResult {
		std::vector<float> dimensions;
		sf::Vector2f scale;
		float buttonWidth;
		sf::Vector2f edgeBefore;
		sf::Vector2f edgeAfter;
	};
	const ResizeCase resizeCases[] = {
		{ 1, false, 1 }, { 7, false, -1 },
		{ 3, true, 1 }, { 5, true, -1 }
	};
	const float resizeTolerance = 0.001f;
	const std::vector<ResizeStep> resizeSteps = {
		{ 8, 52.f, 52.f - resizeTolerance, 52.f + resizeTolerance, false },
		{ 8, 44.f, 44.f - resizeTolerance, 44.f + resizeTolerance, false },
		{ 8, 36.f, 36.f - resizeTolerance, 36.f + resizeTolerance, false },
		{ 8, 28.f, 28.f - resizeTolerance, 28.f + resizeTolerance, false },
		{ 8, 20.f, 20.f - resizeTolerance, 20.f + resizeTolerance, false },
		{ 8, 12.f, 12.f - resizeTolerance, 12.f + resizeTolerance, false },
		{ 8, 4.f, 4.f - resizeTolerance, 4.f + resizeTolerance, false },
		{ 8, 4.f, 4.f - resizeTolerance, 4.f + resizeTolerance, true },
		{ 4, 0.f, -resizeTolerance, resizeTolerance, false },
		{ 1, 0.f, -resizeTolerance, resizeTolerance, true },
		{ -4, 4.f, 4.f - resizeTolerance, 4.f + resizeTolerance, false }
	};
}

void basicMenuResizeLimitTest() {
	// Setup
	for (const ResizeCase& testCase : resizeCases) {
		BasicMenu menu;
		if (!menu.getTexture().create(100, 100)) {
			throw std::runtime_error("BasicMenuTest: Could not create menu texture");
		}
		menu.initPartition(sf::Vector2f(0.2f, 0.8f), sf::Vector2f(0.2f, 0.8f));
		menu.initSprites();
		menu.initSpriteOffsets();
		menu.setPosition(100, 100);
		menu.addButton(std::make_unique<BasicButton>(100.f, 100.f, 60.f, 10.f));
		menu.toggleMenuDecomposition();
		menu.setDraggedStatus(true);
		std::vector<ResizeResult> results;

		// Act
		for (const ResizeStep& step : resizeSteps) {
			const sf::RectangleShape& edge = menu.getSpritePartition(testCase.edge);
			const sf::RectangleShape& middle = menu.getSpritePartition(4);
			sf::Vector2i point(
				static_cast<int>(std::lround(edge.getPosition().x)) + static_cast<int>(edge.getSize().x) / 2,
				static_cast<int>(std::lround(edge.getPosition().y)) + static_cast<int>(edge.getSize().y) / 2);
			if (testCase.horizontal) {
				point.x += testCase.inwardDirection * step.inwardDistance;
				point.y = static_cast<int>(middle.getPosition().y + middle.getSize().y / 2);
			}
			else {
				point.y += testCase.inwardDirection * step.inwardDistance;
				point.x = static_cast<int>(middle.getPosition().x + middle.getSize().x / 2);
			}
			ResizeResult result;
			result.edgeBefore = edge.getPosition();
			menu.handleByDrag(point);
			result.edgeAfter = edge.getPosition();
			for (int i = 0; i < 3; i++) {
				const sf::Vector2f size = menu.getSpritePartition(testCase.horizontal ? i * 3 + 1 : i + 3).getSize();
				result.dimensions.push_back(testCase.horizontal ? size.x : size.y);
			}
			result.scale = menu.getCenterSprite().getScale();
			result.buttonWidth = menu.getButtons()[0]->getSize().x;
			results.push_back(result);
		}

		// Assert
		for (size_t i = 0; i < resizeSteps.size(); i++) {
			const ResizeStep& step = resizeSteps[i];
			const ResizeResult& result = results[i];
			for (float actual : result.dimensions) {
				if (actual < 0 || actual < step.minimumDimension || actual > step.maximumDimension) {
					throw std::runtime_error("BasicMenuTest: Edge " + std::to_string(testCase.edge) +
						" expected dimension " + std::to_string(step.expectedDimension) + ", got " + std::to_string(actual));
				}
			}
			if (result.scale.x < 0 || result.scale.y < 0 || result.buttonWidth < 0) {
				throw std::runtime_error("BasicMenuTest: Negative sprite scale or button width");
			}
			if (step.edgeMustStay && result.edgeAfter != result.edgeBefore) {
				throw std::runtime_error("BasicMenuTest: Invalid drag moved the menu edge");
			}
		}
	}
}
