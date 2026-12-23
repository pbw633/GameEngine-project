#pragma once
#include "baseMenu.h"
#include "BasicButton.h"
#include "PolygonButton.h"
#include "NineSliceComponent.h"
/*
TODO:
	- MenuShape does not make sense as we already have spriteBoarder which is a square already. fix methods to take this into account
*/

class BasicMenu : public BaseMenu, public NineSliceComponent
{
public:
	BasicMenu() {};
	BasicMenu(const BasicMenu&) = delete;
	BasicMenu& operator=(const BasicMenu&) = delete;

	//~BasicMenu();

	// ------------------ Variables ------------------

	// ------------------ Initialization ------------------
	void initBasicMenuByRectangleShape(sf::Vector2f position, float width, float height);	
	
	void initButtons();
	void addAnchoredButton(std::unique_ptr<BaseButton> button, sf::Vector2f anchor, sf::Vector2f selfAnchor, sf::Vector2f scale);

	// ------------------ Setters ------------------

	void setMenuPosition(sf::Vector2f position	);
	void setSize(sf::Vector2f size);

	// ------------------ Getters ------------------
	//sf::RectangleShape& getMenuShape();
	//sf::Vector2f getMenuPosition();
	float getWidth();
	float getHeight();

	sf::Vector2f getPoint(int index);
	sf::Vector2f getCenter() override;
	

	// ------------------ Adders -------------------


	// ------------------ Actions ------------------
	bool containsPoint(sf::Vector2i point) override;
	void isHovered(sf::Vector2i mousePos) override;
	
	void drawMenu(sf::RenderTarget& window);

	void calculateCenter() override;

	void toggleMenuStatus() override;
	void toggleMenuDecomposition();
	
	bool handleButtonsPressed(sf::Vector2i mousePos) override;
	void handleByDrag(sf::Vector2i point);

private:
	// ------------------ Variables ------------------
	sf::RectangleShape menuShape;
	sf::Vector2f center;

	// used for partioning the sprite into subSprites (3x3)
	//std::vector<sf::IntRect> subFrames;
	//std::vector<sf::Sprite> subSprites;

	// helper for debugging the subSprites
	//std::vector<sf::RectangleShape> spritePartitions;
	//sf::Vector2f spritePartitionX;
	//sf::Vector2f spritePartitionY;

	
	bool showSpritePartition = false;
	struct ButtonLayout {
		size_t buttonIndex;
		sf::Vector2f anchor;
		sf::Vector2f selfAnchor;
		sf::Vector2f scale;
	};
	std::vector<ButtonLayout> buttonLayouts;

	// ------------------ Initialization ------------------

	// ------------------ Setters ------------------

	// ------------------ Getters ------------------

	// ------------------ Adders -------------------

	// ------------------ Actions ------------------
	void updateButtons();
	
};