#pragma once
#include "BasicMenu.h"
#include <iostream>
#include <cassert>
#include <functional>



void basicMenuTextureCreationTest();
void objectFactoryCreatesMenuTest();
void objectFactoryDefinitionPathTest();
void objectFactoryActionTest();
void objectFactoryTypeMismatchTest();
void objectFactoryDuplicateTypeTest();
void objectFactoryEmptyConstructorTest();
void objectFactoryUnknownTypeTest();
void objectFactoryNullObjectTest();
void basicMenuUniquePointerTransferTest();
void getBasicMenuCenterTest();
void basicMenuButtonPressTest();
void basicMenuButtonPlacementTest();
void basicMenuDragEdgeInwardTest();
void basicMenuDragToMinimumSizeTest();
void basicMenuDragBelowMinimumKeepsEdgeTest();
void basicMenuDragToZeroSizeTest();
void basicMenuDragBelowZeroKeepsEdgeTest();
void basicMenuDragOutwardFromZeroSizeTest();
void basicMenuDragKeepsButtonOffsetTest();
void basicMenuDragToZeroSizeKeepsScaleNonNegativeTest();