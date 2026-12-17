#include "BasicMenuTests.h"
#include "ObjectFactory.h"
#include "TestSfmlErrors.h"

namespace {
	void createMenuTexture(BasicMenu& menu) {
		if (!menu.getTexture().create(100, 100)) {
			throw std::runtime_error("BasicMenuTest: Could not create menu texture");
		}
	}

	void initializeMenu(BasicMenu& menu) {
		createMenuTexture(menu);
		menu.initPartition(sf::Vector2f(0.2f, 0.8f), sf::Vector2f(0.2f, 0.8f));
		menu.initSprites();
		menu.initSpriteOffsets();
		menu.setPosition(100, 100);
	}
}

void basicMenuTextureCreationTest() {
	// Setup
	BasicMenu menu;
	const sf::Vector2u expectedSize(100, 100);

	// Act
	createMenuTexture(menu);
	const sf::Vector2u actualSize = menu.getTexture().getSize();

	// Assert
	if (actualSize != expectedSize) {
		throw std::runtime_error("BasicMenuTest: Texture has unexpected dimensions");
	}
}

void objectFactoryCreatesMenuTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	context.windowSize = sf::Vector2u(800, 600);
	const sf::Vector2f expectedCenter(400.f, 300.f);
	factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context& context) {
		auto menu = std::make_unique<BasicMenu>();
		menu->initBasicMenuByRectangleShape(sf::Vector2f(context.windowSize.x / 2.f, context.windowSize.y / 2.f), 100.f, 100.f);
		return menu;
	});

	// Act
	auto menu = factory.createObject<BasicMenu>("BasicMenu", "menu.txt", context);
	const sf::Vector2f actualCenter = menu->getCenter();

	// Assert
	if (actualCenter != expectedCenter) {
		throw std::runtime_error("ObjectFactory: Menu did not use the supplied window size");
	}
}

void objectFactoryDefinitionPathTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	const std::string expectedPath = "menu.txt";
	std::string actualPath;
	factory.registerType<BasicMenu>("BasicMenu", [&actualPath](const std::string& path, const ObjectFactory::Context&) {
		actualPath = path;
		return std::make_unique<BasicMenu>();
	});

	// Act
	auto menu = factory.createObject<BasicMenu>("BasicMenu", expectedPath, context);

	// Assert
	if (actualPath != expectedPath) {
		throw std::runtime_error("ObjectFactory: Constructor received the wrong definition path");
	}
}

void objectFactoryActionTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	bool actionCalled = false;
	context.actions.emplace("closeWindow", [&actionCalled]() { actionCalled = true; });
	factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context& context) {
		auto menu = std::make_unique<BasicMenu>();
		auto button = std::make_unique<BasicButton>(0.f, 0.f, 10.f, 10.f);
		button->setButtonMethod(context.actions.at("closeWindow"));
		menu->addButton(std::move(button));
		return menu;
	});
	auto menu = factory.createObject<BasicMenu>("BasicMenu", "menu.txt", context);
	const bool expectedCalled = true;

	// Act
	menu->getButtons()[0]->executeButtonMethod();
	const bool actualCalled = actionCalled;

	// Assert
	if (actualCalled != expectedCalled) {
		throw std::runtime_error("ObjectFactory: Button did not call the supplied action");
	}
}

void objectFactoryTypeMismatchTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context&) {
		return std::make_unique<BasicMenu>();
	});
	const bool expectedException = true;

	// Act
	const bool actualException = TestExceptions::throwsException<std::invalid_argument>([&]() {
		factory.createObject<BasicButton>("BasicMenu", "menu.txt", context);
	});

	// Assert
	if (actualException != expectedException) {
		throw std::runtime_error("ObjectFactory: Mismatched object type should throw");
	}
}

void objectFactoryDuplicateTypeTest() {
	// Setup
	ObjectFactory factory;
	factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context&) {
		return std::make_unique<BasicMenu>();
	});
	const bool expectedException = true;

	// Act
	const bool actualException = TestExceptions::throwsException<std::invalid_argument>([&]() {
		factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context&) {
			return std::make_unique<BasicMenu>();
		});
	});

	// Assert
	if (actualException != expectedException) {
		throw std::runtime_error("ObjectFactory: Duplicate object type should throw");
	}
}

void objectFactoryEmptyConstructorTest() {
	// Setup
	ObjectFactory factory;
	std::function<std::unique_ptr<BasicMenu>(const std::string&, const ObjectFactory::Context&)> constructor;
	const bool expectedException = true;

	// Act
	const bool actualException = TestExceptions::throwsException<std::invalid_argument>([&]() {
		factory.registerType<BasicMenu>("BasicMenu", constructor);
	});

	// Assert
	if (actualException != expectedException) {
		throw std::runtime_error("ObjectFactory: Empty constructor should throw");
	}
}

void objectFactoryUnknownTypeTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	const bool expectedException = true;

	// Act
	const bool actualException = TestExceptions::throwsException<std::invalid_argument>([&]() {
		factory.createObject<BasicMenu>("missing", "menu.txt", context);
	});

	// Assert
	if (actualException != expectedException) {
		throw std::runtime_error("ObjectFactory: Unknown object type should throw");
	}
}

void objectFactoryNullObjectTest() {
	// Setup
	ObjectFactory factory;
	ObjectFactory::Context context;
	factory.registerType<BasicMenu>("BasicMenu", [](const std::string&, const ObjectFactory::Context&) {
		return std::unique_ptr<BasicMenu>();
	});
	const bool expectedException = true;

	// Act
	const bool actualException = TestExceptions::throwsException<std::runtime_error>([&]() {
		factory.createObject<BasicMenu>("BasicMenu", "menu.txt", context);
	});

	// Assert
	if (actualException != expectedException) {
		throw std::runtime_error("ObjectFactory: An empty constructed object should throw");
	}
}

void basicMenuUniquePointerTransferTest() {
	// Setup
	auto menu = std::make_unique<BasicMenu>();
	initializeMenu(*menu);
	const BasicMenu* expectedMenu = menu.get();
	const sf::Texture* expectedTexture = &menu->getTexture();

	// Act
	auto transferredMenu = std::move(menu);
	const BasicMenu* actualMenu = transferredMenu.get();
	const sf::Texture* actualTexture = transferredMenu->getCenterSprite().getTexture();

	// Assert
	if (actualMenu != expectedMenu || actualTexture != expectedTexture) {
		throw std::runtime_error("BasicMenuTest: Pointer transfer changed the menu or sprite texture");
	}
}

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
	initializeMenu(basicMenu);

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

void basicMenuButtonPlacementTest() {
	// Setup
	BasicMenu menu;
	initializeMenu(menu);
	const sf::FloatRect expectedBounds(70.f, 77.5f, 60.f, 15.f);
	const sf::Vector2f expectedPosition(20.f, 20.f);
	const sf::Vector2f newMenuPosition(150.f, 150.f);

	// Act
	menu.initButtons();
	const sf::FloatRect actualBounds = static_cast<BasicButton&>(*menu.getButtons()[0]).getButtonShape().getGlobalBounds();
	menu.setMenuPosition(newMenuPosition);
	const sf::Vector2f actualPosition = static_cast<BasicButton&>(*menu.getButtons()[0]).getButtonPosition();

	// Assert
	if (actualBounds != expectedBounds) {
		throw std::runtime_error("BasicMenuTest: Exit button placement changed");
	}
	if (actualPosition != expectedPosition) {
		throw std::runtime_error("BasicMenuTest: Repositioned button placement changed");
	}
}

namespace {
	const float dragTolerance = 0.001f;
	const int topEdge = 1;
	const int stepsToMinimumSize = 7;

	struct DragEdgeCase {
		int edge;
		bool horizontal;
		int inwardDirection;
	};

	const std::vector<DragEdgeCase> dragEdgeCases = {
		{ 1, false, 1 }, { 7, false, -1 },
		{ 3, true, 1 }, { 5, true, -1 }
	};

	void prepareDraggableMenu(BasicMenu& menu) {
		initializeMenu(menu);
		menu.addButton(std::make_unique<BasicButton>(100.f, 100.f, 60.f, 10.f));
		menu.toggleMenuDecomposition();
		menu.setDraggedStatus(true);
	}

	void dragEdgeInward(BasicMenu& menu, const DragEdgeCase& edgeCase, int distance) {
		const sf::RectangleShape& edge = menu.getSpritePartition(edgeCase.edge);
		const sf::RectangleShape& middle = menu.getSpritePartition(4);
		sf::Vector2i point(
			static_cast<int>(std::lround(edge.getPosition().x)) + static_cast<int>(edge.getSize().x) / 2,
			static_cast<int>(std::lround(edge.getPosition().y)) + static_cast<int>(edge.getSize().y) / 2);
		if (edgeCase.horizontal) {
			point.x += edgeCase.inwardDirection * distance;
			point.y = static_cast<int>(middle.getPosition().y + middle.getSize().y / 2);
		}
		else {
			point.y += edgeCase.inwardDirection * distance;
			point.x = static_cast<int>(middle.getPosition().x + middle.getSize().x / 2);
		}
		menu.handleByDrag(point);
	}

	void dragTopEdge(BasicMenu& menu, int distance) {
		dragEdgeInward(menu, dragEdgeCases[0], distance);
	}

	void dragTopEdgeToMinimumSize(BasicMenu& menu) {
		for (int i = 0; i < stepsToMinimumSize; i++) {
			dragTopEdge(menu, 8);
		}
	}

	void dragTopEdgeToZeroSize(BasicMenu& menu) {
		dragTopEdgeToMinimumSize(menu);
		dragTopEdge(menu, 4);
	}

	float centerHeight(BasicMenu& menu) {
		return menu.getSpritePartition(4).getSize().y;
	}
}

void basicMenuDragEdgeInwardTest() {
	// Setup
	const float expectedCenterDimension = 52.f;
	std::vector<float> returnedDimensions;

	// Act
	for (const DragEdgeCase& edgeCase : dragEdgeCases) {
		BasicMenu menu;
		prepareDraggableMenu(menu);
		dragEdgeInward(menu, edgeCase, 8);
		const sf::Vector2f size = menu.getSpritePartition(4).getSize();
		returnedDimensions.push_back(edgeCase.horizontal ? size.x : size.y);
	}

	// Assert
	for (size_t i = 0; i < dragEdgeCases.size(); i++) {
		if (std::abs(returnedDimensions[i] - expectedCenterDimension) > dragTolerance) {
			throw std::runtime_error("BasicMenuTest: Dragging edge " + std::to_string(dragEdgeCases[i].edge) + " inward gave the wrong center size");
		}
	}
}

void basicMenuDragToMinimumSizeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	const float expectedCenterHeight = 4.f;

	// Act
	dragTopEdgeToMinimumSize(menu);
	const float returnedCenterHeight = centerHeight(menu);

	// Assert
	if (std::abs(returnedCenterHeight - expectedCenterHeight) > dragTolerance) {
		throw std::runtime_error("BasicMenuTest: Center height after repeated drags is wrong");
	}
}

void basicMenuDragBelowMinimumKeepsEdgeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	dragTopEdgeToMinimumSize(menu);
	const sf::Vector2f expectedEdgePosition = menu.getSpritePartition(topEdge).getPosition();

	// Act
	dragTopEdge(menu, 8);
	const sf::Vector2f returnedEdgePosition = menu.getSpritePartition(topEdge).getPosition();

	// Assert
	if (returnedEdgePosition != expectedEdgePosition) {
		throw std::runtime_error("BasicMenuTest: Drag below the minimum size moved the edge");
	}
}

void basicMenuDragToZeroSizeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	dragTopEdgeToMinimumSize(menu);
	const float expectedCenterHeight = 0.f;

	// Act
	dragTopEdge(menu, 4);
	const float returnedCenterHeight = centerHeight(menu);

	// Assert
	if (std::abs(returnedCenterHeight - expectedCenterHeight) > dragTolerance) {
		throw std::runtime_error("BasicMenuTest: Center height should be zero");
	}
}

void basicMenuDragBelowZeroKeepsEdgeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	dragTopEdgeToZeroSize(menu);
	const sf::Vector2f expectedEdgePosition = menu.getSpritePartition(topEdge).getPosition();

	// Act
	dragTopEdge(menu, 1);
	const sf::Vector2f returnedEdgePosition = menu.getSpritePartition(topEdge).getPosition();

	// Assert
	if (returnedEdgePosition != expectedEdgePosition) {
		throw std::runtime_error("BasicMenuTest: Drag below zero size moved the edge");
	}
}

void basicMenuDragOutwardFromZeroSizeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	dragTopEdgeToZeroSize(menu);
	const float expectedCenterHeight = 4.f;

	// Act
	dragTopEdge(menu, -4);
	const float returnedCenterHeight = centerHeight(menu);

	// Assert
	if (std::abs(returnedCenterHeight - expectedCenterHeight) > dragTolerance) {
		throw std::runtime_error("BasicMenuTest: Dragging outward from zero gave the wrong center height");
	}
}

void basicMenuDragKeepsButtonOffsetTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	const sf::Vector2f expectedButtonOffset(0.f, 5.f);

	// Act
	dragTopEdge(menu, 8);
	const sf::Vector2f buttonPosition = static_cast<BasicButton&>(*menu.getButtons()[0]).getButtonPosition();
	const sf::FloatRect middleBounds = menu.getCenterSprite().getGlobalBounds();
	const sf::Vector2f returnedButtonOffset = buttonPosition - sf::Vector2f(middleBounds.left, middleBounds.top);

	// Assert
	if (std::abs(returnedButtonOffset.x - expectedButtonOffset.x) > dragTolerance ||
		std::abs(returnedButtonOffset.y - expectedButtonOffset.y) > dragTolerance) {
		throw std::runtime_error("BasicMenuTest: Dragging changed the button placement");
	}
}

void basicMenuDragToZeroSizeKeepsScaleNonNegativeTest() {
	// Setup
	BasicMenu menu;
	prepareDraggableMenu(menu);
	const bool expectedNonNegative = true;

	// Act
	dragTopEdgeToZeroSize(menu);
	const sf::Vector2f scale = menu.getCenterSprite().getScale();
	const float buttonWidth = menu.getButtons()[0]->getSize().x;
	const bool returnedNonNegative = scale.x >= 0 && scale.y >= 0 && buttonWidth >= 0;

	// Assert
	if (returnedNonNegative != expectedNonNegative) {
		throw std::runtime_error("BasicMenuTest: Negative sprite scale or button width");
	}
}
