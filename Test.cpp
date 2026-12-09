#pragma once
#include <iostream>
#include <cassert>
#include <cmath>
#include <fstream>
#include <functional>
#include <sstream>
#include "Heap.h"
#include "Organism.h"
#include "StorageContainer.h"
#include "MapCSVExporter.h"
#include "Grid.h"
#include "BasicButtonTests.h"
#include "PolygonButtonTests.h"
#include "BasicMenuTests.h"	
#include "FontManagerTests.h"
#include "TextureManagerTests.h"
#include "AssetRegistryTests.h"

/*
TODO:
This is a list of tests that should be done:
- test the pathfinding of an organism and make a wall it should get passed 
- Delete minimum with multiple elements in heap
- splitt tthis file up into several files for each class that should be tested
*/
int failedTests = 0;

bool approximatelyEqual(float actual, float expected) {
	constexpr float tolerance = 0.0001f;
	return std::fabs(actual - expected) <= tolerance;
}

void runTest(const std::string& testName, std::function<void()> testFunc) {
	try {
		testFunc();
		std::cout << "[PASS] " << testName << "\n";
	}
	catch (const std::exception& e) {
		std::cerr << "[FAIL] " << testName << "\n";
		std::cerr << "  Error: " << e.what() << "\n";
		failedTests++;
	}
	catch (...) {
		std::cerr << "[FAIL] " << testName << "\n";
		failedTests++;
	}
}

// Simple function to initialize a grid but not its neighbors
std::vector<std::vector<Tile>> declareTestGrid(int numberOfTiles) {
	int cols = 1;
	int rows = numberOfTiles; 
	Grid gridClass = Grid(rows, cols);
	
	std::vector<std::vector<Tile>> grid = gridClass.getGrid();
	
	return(grid);
}

std::vector<std::vector<Tile>> declareTestGrid(int rows,int cols) {
	Grid gridClass = Grid(rows,cols);
	std::vector<std::vector<Tile>> grid = gridClass.getGrid();
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			grid[i][j].wall = false; 
		}
	}
	
	return(grid);
}

//Heap-tests
void minHeapInsertTest() {
	//Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(4);
	grid[0][0].f = 3.25f;
	grid[1][0].f = 2.5f;
	grid[2][0].f = 5.75f;
	grid[3][0].f = 1.125f;
	std::vector<float> expectedValues = { 1.125f, 2.5f, 5.75f, 3.25f };

	Min_heap sorter;

	//act
	sorter.insert( &grid[0][0] );
	sorter.insert( &grid[1][0] );
	sorter.insert( &grid[2][0] );
	sorter.insert( &grid[3][0] );
	
	int lengthOfHeap = sorter.heap.size();

	
	// assert
	if (sorter.heap.size() != expectedValues.size()) {
		throw std::runtime_error("heap size mismatch");
	}

	for (int i = 0; i < lengthOfHeap; i++) {
		if (!approximatelyEqual(sorter.heap[i]->f, expectedValues[i])) {
			throw std::runtime_error("heap is not as expected");
		}
	}
	
}
/*
- The test asserts that the size of initial size, size after insert, size after delMin and checks if it is the correct value that is returned 
- The minimum size should be 1 where we might have a nullptr at the first entrance.
*/
void delMinTestOneElement() {
	// Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(4);
	grid[0][0].f = 3.125f;
	Min_heap sorter;

	// Act
	std::vector<Tile*> heapBeforeInsert = sorter.heap;
	int lengthBeforeInsert = sorter.heap.size();
	
	sorter.insert(&grid[0][0]);

	int lengthBeforeRemoval = sorter.heap.size();

	Tile* minimumTile = sorter.delMin();
	std::vector<Tile*> heapAfterDeletion = sorter.heap;
	int lengthAfterRemoval = sorter.heap.size();

	// Assert
	if (lengthBeforeInsert != 1 || heapBeforeInsert[0] != nullptr) {
		throw std::runtime_error("heap size mismatch with initial size");
	}

	if (lengthBeforeRemoval != 1 || lengthAfterRemoval != 1) {
		throw std::runtime_error("heap size mismatch");
	}

	if (!approximatelyEqual(minimumTile->f, 3.125f)) {
		throw std::runtime_error("Wrong tile-value returned");
	}
	
	if (heapAfterDeletion[0] != nullptr) {
		throw std::runtime_error("Not a null-pointer after deletion");
	}
}

void changeFValueToLessThanParentTest() {
	//Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(4);
	grid[0][0].f = 3.25f;
	grid[1][0].f = 2.5f;
	grid[2][0].f = 5.75f;
	grid[3][0].f = 1.125f;
	std::vector<float> expectedValues = { 0.25f, 2.5f, 1.125f, 3.25f };

	Min_heap sorter;

	//act
	sorter.insert(&grid[0][0]);
	sorter.insert(&grid[1][0]);
	sorter.insert(&grid[2][0]);
	sorter.insert(&grid[3][0]);

	sorter.changeFValue(2, 0.25f);

	int lengthOfHeap = sorter.heap.size();


	// assert
	if (sorter.heap.size() != expectedValues.size()) {
		throw std::runtime_error("heap size mismatch");
	}

	for (int i = 0; i < lengthOfHeap; i++) {
		if (!approximatelyEqual(sorter.heap[i]->f, expectedValues[i])) {
			throw std::runtime_error("heap is not as expected");
		}
	}
}
void changeFValueToMoreThanParentTest() {
	//Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(5);
	grid[0][0].f = 3.25f;
	grid[1][0].f = 2.5f;
	grid[2][0].f = 5.75f;
	grid[3][0].f = 1.125f;
	grid[4][0].f = 10.25f;
	std::vector<float> expectedValues = { 1.125f, 3.25f, 5.75f, 6.5f, 10.25f };

	Min_heap sorter;

	//act
	sorter.insert(&grid[0][0]);
	sorter.insert(&grid[1][0]);
	sorter.insert(&grid[2][0]);
	sorter.insert(&grid[3][0]);
	sorter.insert(&grid[4][0]);

	sorter.changeFValue(1, 6.5f);

	int lengthOfHeap = sorter.heap.size();


	// assert
	if (sorter.heap.size() != expectedValues.size()) {
		throw std::runtime_error("heap size mismatch");
	}

	for (int i = 0; i < lengthOfHeap; i++) {
		if (!approximatelyEqual(sorter.heap[i]->f, expectedValues[i])) {
			throw std::runtime_error("heap is not as expected");
		}
	}

}

//Map-tests
void createMapTest() {
	// Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(3,3);
	grid[0][0].wall = true;
	grid[1][0].wall = true;
	grid[2][0].wall = true;
	grid[2][1].wall = true;

	std::vector<int> expectedXValue		 = {0,0,0,
											1,1,1,
											2,2,2 };
	std::vector<int> expectedYValue		 = {0,1,2,
											0,1,2,
											0,1,2 };
	std::vector<int> expectedWalkableValue = {0,1,1,
											0,1,1,
											0,0,1 };

	MapCSVExporter mapHelper; 
	std::string filename = "testMapCreationTest.csv";

	// Act
	mapHelper.saveMap( filename , grid );

	// Assert
	std::ifstream file(filename);
	if (!file.is_open()) {
		throw std::runtime_error("File did not open!");
	}
	std::string line;
	if (!std::getline(file, line) || line != "x,y,walkable,tile_type,elevation") {
		throw std::runtime_error("Unexpected map CSV header");
	}

	size_t i = 0;
	while (std::getline(file, line)) {
		if (i >= expectedXValue.size()) {
			throw std::runtime_error("Map CSV contains more tiles than expected");
		}
		std::stringstream ss(line);

		std::string xValue;
		std::string yValue;
		std::string walkableValue;

		// coordinates
		std::getline(ss, xValue, ',');
		std::getline(ss, yValue, ',');
		std::getline(ss, walkableValue, ',');

		int xRow = std::stoi(xValue);
		int yCol = std::stoi(yValue);
		int walkable = std::stoi(walkableValue);

		if (xRow != expectedXValue[i] || yCol != expectedYValue[i] || walkable != expectedWalkableValue[i]) {
			throw std::runtime_error("Map CSV did not match expected coordinates and walkability");
		}

		++i;
	}
	if (i != expectedXValue.size()) {
		throw std::runtime_error("Map CSV is missing tile rows");
	}
}

void loadMapTest() {
	// Setup
	std::vector<std::vector<Tile>> grid = declareTestGrid(3, 3);
	
	std::vector<std::vector<bool>> expectedWallValue = { {true,false,false},{true,false,false},{true,true,false},};

	MapCSVExporter mapHelper;
	std::string filename = "testMapCreationTest.csv";
	
	// Act 
	mapHelper.loadMap(filename, grid);

	// Assert
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (grid[i][j].wall != expectedWallValue[i][j]) {
				throw std::runtime_error("File was not loaded correctly!");
			}
		}
	}
}

// Entity-tests
void storageAddTest() {
	// Setup
	Item item = Item();
	StorageContainer storage = StorageContainer();
	
	// Act
	int sizeOfInventoryBeforeAddition = storage.inventory.size();
	storage.addItem( &item );
	int sizeOfInventoryAfterAddition = storage.inventory.size();

	// Assert
	if ( sizeOfInventoryBeforeAddition != 0 ) {
		throw std::runtime_error("Initial size of storage is not 0!");
	}
	if (sizeOfInventoryAfterAddition != 1) {
		throw std::runtime_error("Item was not added to the storage");
	}
}

void storageRemovalTest() {
	// Setup
	Item item0 = Item();
	Item item1 = Item();
	Item item2 = Item();
	Item item3 = Item();
	Item item4 = Item();

	StorageContainer storage = StorageContainer();

	// Act
	storage.addItem(&item0);
	storage.addItem(&item1);
	storage.addItem(&item2);
	storage.addItem(&item3);
	storage.addItem(&item4);

	int storageSize = storage.inventory.size();

	storage.dropItem(0);
	int storageSizeFirst = storage.inventory.size();
	std::vector<Item*> inventoryAfterFirstRemoval = storage.inventory;

	storage.dropItem(3);
	int storageSizeSecond = storage.inventory.size();
	std::vector<Item*> inventoryAfterSecondRemoval = storage.inventory;

	storage.dropItem(1);
	int storageSizeThird = storage.inventory.size();

	// Assert
	if (storageSize != 5 || storageSizeFirst != 4 || storageSizeSecond != 3 || storageSizeThird != 2) {
		throw std::runtime_error("Unexpected inventory size after removal");
	}
	if (inventoryAfterFirstRemoval != std::vector<Item*>({ &item1, &item2, &item3, &item4 }) ||
		inventoryAfterSecondRemoval != std::vector<Item*>({ &item1, &item2, &item3 }) ||
		storage.inventory != std::vector<Item*>({ &item1, &item3 })) {
		throw std::runtime_error("Wrong items have been removed");
	}

}

//Test organism can calculate the path
void organismPathCalculationTest() {
	// Setup
	int gridDim = 7;
	Grid gridSetup = Grid(gridDim, gridDim);
	gridSetup.setGridWallStatus(false);
	std::vector<std::vector<Tile>>& grid = gridSetup.getGrid();
		
	// creates a wall between the goal and the starting point
	
	for (int i = 0; i < 6; i++){ 
		grid[i][1].wall = true; 
	}
	
	Organism organism = Organism(&grid);
	organism.setPosition(&grid[0][6]);
	
	// Act
	organism.calculatePath(&grid[0][0]);
	
	std::vector<Tile*> path = organism.getCalculatedPath();

	// Assert
	if (path[0] != &grid[0][0]) {
		throw std::runtime_error("The end location of the calculated path is not equal to the desired path");
	}
	
}

void mouseInGridDetectionTest() {
	// Setup
	int gridDim = 10;
	Grid gridSetup = Grid(gridDim, gridDim);

	std::vector<std::pair<int,int>> expectedResultInGrid;
	for (int i = 0; i < gridDim; i++) {
		for (int j = 0; j < gridDim; j++) {
			expectedResultInGrid.push_back({i,j});
		}
	}
	std::pair<int, int> expectedResultOutsideGrid = { -1,-1 };

	// Act
	std::vector<std::pair<int, int >> estimatedMouseTileLocationInGrid;
	std::vector<std::pair<int, int>> estimatedMouseTileLocationOutsideGrid;

	// inside grid
	for (int i = 0; i < gridDim; i++) {
		for (int j = 0; j < gridDim; j++) {
			Tile& tile = gridSetup.getTile(i, j);
			estimatedMouseTileLocationInGrid.push_back(
				gridSetup.getTileAtPosition(sf::Vector2i(static_cast<int>(tile.midx), static_cast<int>(tile.midy))));
		}
	}

	// outside grid along all four edges, including both sides of each corner
	for (int j = 0; j < gridDim; j++) {
		Tile& topTile = gridSetup.getTile(0, j);
		Tile& bottomTile = gridSetup.getTile(gridDim - 1, j);
		estimatedMouseTileLocationOutsideGrid.push_back(gridSetup.getTileAtPosition(sf::Vector2i(
			static_cast<int>(topTile.midx), static_cast<int>(topTile.getBoundingBoxMinY() - 2.f))));
		estimatedMouseTileLocationOutsideGrid.push_back(gridSetup.getTileAtPosition(sf::Vector2i(
			static_cast<int>(bottomTile.midx), static_cast<int>(bottomTile.getBoundingBoxMaxY() + 2.f))));
	}
	for (int i = 0; i < gridDim; i++) {
		Tile& leftTile = gridSetup.getTile(i, 0);
		Tile& rightTile = gridSetup.getTile(i, gridDim - 1);
		estimatedMouseTileLocationOutsideGrid.push_back(gridSetup.getTileAtPosition(sf::Vector2i(
			static_cast<int>(leftTile.getBoundingBoxMinX() - 2.f), static_cast<int>(leftTile.midy))));
		estimatedMouseTileLocationOutsideGrid.push_back(gridSetup.getTileAtPosition(sf::Vector2i(
			static_cast<int>(rightTile.getBoundingBoxMaxX() + 2.f), static_cast<int>(rightTile.midy))));
	}

	// Assert
	if (estimatedMouseTileLocationInGrid.size() != expectedResultInGrid.size()) {
		throw std::runtime_error("Unexpected number of inside-grid mouse samples");
	}
	for (size_t i = 0; i < expectedResultInGrid.size(); i++) {
		if (estimatedMouseTileLocationInGrid[i] != expectedResultInGrid[i]) {
			throw std::runtime_error("MouseToGrid estimated wrong inside-grid tile!");
		}
	}

	if (estimatedMouseTileLocationOutsideGrid.size() != 4 * gridDim) {
		throw std::runtime_error("Unexpected number of outside-grid edge samples");
	}
	for (const auto& detectedTile : estimatedMouseTileLocationOutsideGrid) {
		if (detectedTile != expectedResultOutsideGrid) {
			throw std::runtime_error("MouseToGrid estimated a tile outside the grid!");
		}
	}
}

#ifdef TEST_MODE  // debug-Test to run this
void runAssetManagerTests() {
	runTest("Texture manager initial state Test", textureManagerInitialStateTest);
	runTest("Texture manager load Test", textureManagerLoadTest);
	runTest("Texture manager names Test", textureManagerNamesTest);
	runTest("Texture manager lookup Test", textureManagerLookupTest);
	runTest("Texture manager remove Test", textureManagerRemoveTest);
	runTest("Texture manager clear Test", textureManagerClearTest);
	runTest("Texture manager empty errors Test", textureManagerEmptyErrorsTest);
	runTest("Texture manager populated errors Test", textureManagerPopulatedErrorsTest);
	runTest("Font manager initial state Test", fontManagerInitialStateTest);
	runTest("Font manager load Test", fontManagerLoadTest);
	runTest("Font manager names Test", fontManagerNamesTest);
	runTest("Font manager reference Test", fontManagerReferenceTest);
	runTest("Font manager remove Test", fontManagerRemoveTest);
	runTest("Font manager clear Test", fontManagerClearTest);
	runTest("Font manager empty errors Test", fontManagerEmptyErrorsTest);
	runTest("Font manager populated errors Test", fontManagerPopulatedErrorsTest);
	runTest("Asset registry load Test", assetRegistryLoadTest);
	runTest("Asset registry errors Test", assetRegistryErrorsTest);
}

int main(int argc, char* argv[]) {
	if (argc == 2 && std::string(argv[1]) == "--asset-registry") {
		runAssetManagerTests();
		return failedTests == 0 ? 0 : 1;
	}

	// run tests
	runTest("Min_Heap Insert Test", minHeapInsertTest);
	runTest("Change F-Value To Less Than Parent Test", changeFValueToLessThanParentTest);
	runTest("Change F-Value To More Than Parent Test", changeFValueToMoreThanParentTest);
	runTest("Save grid Test", createMapTest);
	runTest("Load grid Test", loadMapTest);
	runTest("Delete minimum in heap Test", delMinTestOneElement);
	runTest("Add item to storage Test", storageAddTest);
	runTest("Remove items from storage Test", storageRemovalTest);
	runTest("calculation of path for organism Test", organismPathCalculationTest);
	runTest("calculation mouse to grid coordinates Test", mouseInGridDetectionTest);
	// BasicButton
	runTest("Get values from BasicButton Test", getBasicButtonValuesTest);
	runTest("Set Width of basicButton Test", setBasicButtonWidthTest);
	runTest("Set Height of basicButton Test", setBasicButtonHeightTest);
	runTest("Set position of BasicButton Test", setBasicButtonPositionTest);
	runTest("Overlapping of Basicbuttons Test", buttonOverlapsButtonTest);
	runTest("Resize BasicButton Test", resizeBasicButtonTest);
	runTest("BasicButton inside RectangleShape Test", basicButtonInsideMenuTest);
	runTest("BasicButton Get Point Test", basicButtonGetPointTest);
	runTest("BasicButton Contains Point Test", basicButtonContainsPointTest);
	// PolygonButton
	runTest("Initialize PolygonButton Test", initPolygonButtonTest);
	runTest("Add Point to PolygonButton Test", addPointToPolygonTest);
	runTest("Set Center of PolygonButton Test", setCenterOfPolygonButtonTest);
	runTest("Change point of PolygonButton Test", changePointAtIndexOfPolygonButtonTest);
	runTest("Remove point of PolygonButton Test", removePointInPolygonButtonTest);
	runTest("Resize PolygonButton Test", resizePolygonButtonTest);

	// BasicMenu
	runTest("Get Center from BasicMenu Test", getBasicMenuCenterTest);
	runTest("BasicMenu Button Press Test", basicMenuButtonPressTest);

	// Asset managers
	runAssetManagerTests();

	// Number of failed tests
	if (failedTests > 0) {
		std::cerr << "Amount of failed tests: " << failedTests << "\n";
		return 1;
	}

	std::cout << "All tests completed! \n";

	return 0;
}
#endif