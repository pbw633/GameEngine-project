# Code review & suggestions – GameEngine-project (`simple_game`)

> **No source code was changed.** This file is the only thing that was added.
> Everything below comes from reading the code. I did **not** build or run the program or the tests, so items marked *(verify)* should be checked before acting on them.
> Names such as `Class::method` are used instead of line numbers, because line numbers change as soon as you edit.

---

## 1. How to read this document

Every suggestion has an ID, a **difficulty** and a **type**.

| Difficulty | Meaning |
|---|---|
| 🟢 **1 – Very easy** | A few lines, minutes, one place |
| 🟢 **2 – Easy** | Up to ~1 hour, one or two files |
| 🟡 **3 – Medium** | A few hours, touches several files |
| 🟠 **4 – Hard** | About a day or more, changes the design of a part of the program |
| 🔴 **5 – Very hard** | Large refactor / architecture change |

Types: 🐞 **Bug** (wrong behaviour or undefined behaviour), ⚡ **Perf** (efficiency), 🧹 **Clean** (readability / maintainability), 🏗️ **Arch** (structure), 🔧 **Build** (project / repo), 🧪 **Test**.

**Impact** (how much it matters): High / Medium / Low.

---

## 2. Overview (sorted by difficulty – good for picking quick wins)

### 🟢 1 – Very easy
| ID | Title | Type | Impact |
|---|---|---|---|
| B1 | A\* crashes when the target cannot be reached | 🐞 | **High** |
| B2 | Uninitialised/stale "tile under mouse" in `Grid` | 🐞 | **High** |
| B5 | `BaseButton::getTextSize()` calls itself forever | 🐞 | Medium |
| B6 | `toggleShowButtonShape()` does nothing (`!=` instead of `=`) | 🐞 | Low |
| B7 | `calculateSpriteOffsetsAtIndices` – `switch` without `break` | 🐞 | Medium |
| B8 | Missing virtual destructors on polymorphic classes | 🐞 | **High** |
| B15 | Scale sign read through `int` (breaks if sprite is scaled < 1) | 🐞 | Low |
| B16 | WASD debug movement desyncs the player sprite | 🐞 | Low |
| B18 | `Tile` default constructor leaves values uninitialised | 🐞 | Medium |
| B21 | FPS calculation divides by zero | 🐞 | Low |
| B22 | Texture is loaded twice + unreachable code (`StorageContainer`) | 🐞 | Low |
| B25 | Hover colour is not reset when the mouse leaves the menu | 🐞 | Low |
| P3 | `calculatePath` copies the neighbour vector for every node | ⚡ | Medium |
| P6 | `std::cout` (and `std::endl`) inside event handling / loops | ⚡ | Low |
| P7 | No frame limit / VSync | ⚡ | Medium |
| P11 | Textures/sprites returned and passed by value | ⚡ | Low |
| C11 | `const bool running() const` | 🧹 | Low |
| C15 | Initialise all members | 🧹 | Medium |
| R1 | `Release\|x64` has no SFML libraries configured | 🔧 | Medium |
| R3 | Set C++ standard and higher warning level | 🔧 | Medium |
| R6 | README is outdated | 🔧 | Low |
| R8 | Font file name case (`ARIAL.ttf` vs `ARIAL.TTF`) + relative paths | 🔧 | Low |
| T2 | Weak/incorrect assertions in existing tests | 🧪 | Medium |
| T3 | Tests depend on each other through a file | 🧪 | Low |

### 🟢 2 – Easy
| ID | Title | Type | Impact |
|---|---|---|---|
| B4 | `sf::Event ev` used outside the event loop (stale / uninitialised) | 🐞 | **High** |
| B9 | `getPoint()` without return / returning dummy values | 🐞 | Medium |
| B11 | `MapCSVExporter`: off-by-one, no error handling, wrong column name | 🐞 | Medium |
| B14 | Mouse events use last frame's mouse position; no world-coordinate mapping | 🐞 | Medium |
| B19 | Fullscreen toggle recreates the window with different settings | 🐞 | Medium |
| B26 | `BasicMenu::setMenuPosition` – wrong axis and same position for all buttons | 🐞 | Medium |
| P5 | `copyToImage()` on every click in `pointInSprite` | ⚡ | Medium |
| P8 | Grid vertex-building code duplicated in `initGrid`/`resize` | ⚡/🧹 | Low |
| P9 | `Grid::update` does mouse picking every frame, even if the mouse did not move | ⚡ | Low |
| P13 | `resetPathfinding` touches every tile on every search | ⚡ | Low |
| C1 | Remove dead code | 🧹 | Medium |
| C3 | Const-correctness / pass by `const&` | 🧹 | Medium |
| C4 | Header hygiene (SFML Audio/Network everywhere, circular includes) | 🧹 | Medium |
| C5 | Magic numbers → named constants | 🧹 | Medium |
| C6 | Typos in names | 🧹 | Low |
| C7 | Public data members | 🧹 | Medium |
| C8 | Mixed encoding (garbled Danish characters) and mixed languages | 🧹 | Low |
| C9 | Replace `cout` debugging with a small logger | 🧹 | Low |
| C16 | Random walls generated inside the `Tile` constructor, never seeded | 🧹 | Medium |
| R2 | Test code is compiled into the game for some configurations | 🔧 | Medium |
| T1 | Some tests are probably out of date | 🧪 | Medium |
| T4 | `declareTestGrid` copies a grid whose neighbour pointers then dangle | 🧪 | Medium |
| T5 | Important cases are not tested | 🧪 | Medium |

### 🟡 3 – Medium
| ID | Title | Type | Impact |
|---|---|---|---|
| B10 | `PolygonButton`: private inheritance, double offset in `setCenter` | 🐞 | Medium |
| B12 | A\* heuristic wrong for this grid layout; open-set update incomplete | 🐞 | Medium |
| B17 | `Grid::transform` is never applied; `resize` breaks hard-coded offsets | 🐞 | Medium |
| B27 | Sprite movement is frame/timer dependent and drifts | 🐞 | Medium |
| P2 | A\* open/closed lookup is O(n) → O(n²) search | ⚡ | **High** |
| P4 | Every `Tile` carries a lot of unused data (sf::Text, ConvexShape, …) | ⚡ | Medium |
| P12 | One `sf::Font` / `sf::Texture` per object | ⚡ | Medium |
| C2 | Duplicated code | 🧹 | Medium |
| C13 | Replace `spriteIndexY` numbers and big `if` chains with an `enum` + table | 🧹 | Medium |
| A2 | Rule of 0/3/5 for classes that hold SFML textures/sprites; finish the Managers | 🏗️ | **High** |
| A9 | Level save/load without blocking console input | 🏗️ | Medium |
| R4 | Repo hygiene: SFML binaries committed | 🔧 | Low |
| R5 | VS Code build setup (CMake) | 🔧 | Medium |
| T6 | Use a real test framework | 🧪 | Medium |

### 🟠 4 – Hard
| ID | Title | Type | Impact |
|---|---|---|---|
| A1 | Stable tile identity (indices instead of raw pointers) | 🏗️ | Medium |
| A4 | Move pathfinding out of `Organism` / `Tile` into its own class | 🏗️ | Medium |
| A5 | Delta-time based game loop | 🏗️ | Medium |
| A7 | UI hierarchy: composition instead of `BasicMenu : BaseMenu, NineSliceComponent` | 🏗️ | Medium |
| A8 | Rewrite `NineSliceComponent` (size-based instead of drag-offset-based) | 🏗️ | Medium |
| A10 | Use `sf::View` for camera, zoom and fullscreen | 🏗️ | Medium |

### 🔴 5 – Very hard
| ID | Title | Type | Impact |
|---|---|---|---|
| A3 | Separate game data/logic from rendering (testable core) | 🏗️ | Medium |
| A6 | Split the `Game` class (states, input, level, UI routing) | 🏗️ | Medium |

---

## 3. Bugs 🐞

### B1 – A\* crashes when the target cannot be reached 🟢 1 · High
**Where:** `Organism::calculatePath`, `Min_heap::delMin`, `Min_heap` constructor.
**Problem:** `Min_heap` always contains a `nullptr` sentinel in `heap[0]`; when the last element is removed, `delMin` sets `heap[0] = nullptr` but the vector keeps size 1. `calculatePath` tests `sorter.heap.size() > 0`, which is therefore **always true**, so the "no solution… Panic" branch is unreachable. When the open set is exhausted, `current = heap[0]` is `nullptr` and `current->yRow` dereferences a null pointer → crash.
It is not a rare case: with ~30 % random walls there are always a few open tiles that are completely surrounded by walls, and clicking one of them crashes the game. The start tile `(0, cols-1)` is also forced to non-wall without checking its neighbours.
**Suggestion:**
- Add `bool Min_heap::empty() const` (`heap.empty() || heap[0] == nullptr`) and use it in `calculatePath`.
- Better: remove the sentinel altogether (see B-note in P2) – a normal 0-based heap or `std::priority_queue` has a real `empty()`.
- Add a unit test with a fully enclosed target (T5).

### B2 – "Tile under mouse" is uninitialised, and stale after the mouse leaves the grid 🟢 1 · High
**Where:** `Grid` constructors, `Grid::getTileAtPosition`, `Grid::update`, `Game::leftMouseClickExecution`.
**Problems:**
1. `currentDetectedTileByMouse`, `previousDetectedTileByMouse` (and `dirVecBuffer` for the default constructor) are never initialised. On the first `update`, `updateHoveredTileBorder` tests `previous.first != -1 || previous.second != -1`; with garbage values it writes into `gridLines[garbage]` → undefined behaviour.
2. `getTileAtPosition` only sets `currentDetectedTileByMouse` when it **finds** a tile. When the mouse is outside the grid (or between tiles) it returns `{-1,-1}` but leaves the old value in the member. The last hovered tile stays highlighted, and clicking anywhere (even outside the grid or on the menu) sends the player to that old tile.
3. A getter that changes state (`getTileAtPosition`) is surprising.
**Suggestion:** initialise both pairs with `{-1,-1}` in the class definition; make `getTileAtPosition` a pure function (no side effect) and in `Grid::update` do `currentDetectedTileByMouse = getTileAtPosition(mousePos);`. Also use `&&` instead of `||` in the `!= -1` checks (a pair with only one `-1` is invalid anyway).

### B3 – Hidden pause menu can still be clicked 🟢 1 · High
**Where:** `Game::leftMouseClickExecution`, `BasicMenu::handleButtonsPressed` (also `isHovered`, `handleByDrag`, `toggleDraggingIfPointContained`).
**Problem:** `handleButtonsPressed` only checks `containsPoint`, not `getToggleState()`. If the menu is closed (Tab), clicking where the menu would be still executes the Exit button → the window closes. The same click also starts pathfinding to the tile below the menu (click-through).
**Suggestion:** return early in all `BasicMenu` input methods when the menu is not toggled on. In `Game::leftMouseClickExecution`, let the UI "consume" the click first (`if (pauseMenu.handleButtonsPressed(...)) return;`, i.e. make it return `bool`).

### B4 – `sf::Event ev` is used outside the event loop 🟢 2 · High
**Where:** `Game::createLevel`, `loadLevel`, `debugModeActivationSwitch` (all read the member `ev`).
**Problem:** `ev` is never initialised, and `window->pollEvent(ev)` only writes to it when it returns `true`. After the loop `ev` contains the *last* polled event, which stays the same until the next event arrives. So:
- on the first frame `ev.type` is uninitialised;
- a `KeyReleased C` stays "active" in `ev` and `createLevel` can trigger again and again (each time blocking on `std::cin`);
- `debugModeActivationSwitch` tests `ev.key.code == C && ev.key.code == LControl` – never true – and is never called.
**Suggestion:** handle `C`, `L`, `Enter`, `Ctrl+C` inside the `switch` in `pollEvents` (set a flag or call the function from there), and make `ev` a local variable of `pollEvents`. For Ctrl+C use `ev.key.control && ev.key.code == sf::Keyboard::C`.

### B5 – `BaseButton::getTextSize()` is infinitely recursive 🟢 1 · Medium
`return this->getTextSize();` → stack overflow if ever called. Should be `return buttonText.getCharacterSize();`.

### B6 – `BaseButton::toggleShowButtonShape()` does nothing 🟢 1 · Low
`showButtonShape != showButtonShape;` is a comparison, not an assignment. Use `showButtonShape = !showButtonShape;`. (`UIComponent::toggleSpriteBoarder()` is also an empty body.)

### B7 – `NineSliceComponent::calculateSpriteOffsetsAtIndices` falls through 🟢 1 · Medium
**Problem:** the `switch` has no `break`, so e.g. index `0` also recalculates 1–8. It may accidentally "work" now, so after adding `break;` re-test dragging/resizing of the pause menu.
**Also:** `expandRightToPoint` uses `getSpritePartition(3)` for the height/width of the bounds test where partition `5` is meant; error messages in `expandDown/Left/Right/moveSlicesToPoint` all say `expandUpToPoint` (copy-paste).

### B8 – Missing virtual destructors 🟢 1 · High
**Where:** `UIComponent`, `BaseButton`, `BaseMenu`, `StorageContainer`, `Item` (comment in `Item.h` says "base class of all items").
**Problem:** `BaseMenu` stores `std::unique_ptr<BaseButton>` pointing at `BasicButton` objects. Deleting a derived object through a base pointer without a virtual destructor is undefined behaviour (derived members such as `sf::Texture`, `sf::Sprite` may not be destroyed properly). `UIComponent` even has `//virtual ~UIComponent() = default;` commented out.
**Suggestion:** add `virtual ~UIComponent() = default;` (this makes the whole hierarchy safe) and the same in `BaseMenu`, `StorageContainer`, `Item`.

### B9 – `getPoint()` without return / dummy values 🟢 2 · Medium
- `BasicButton::getPoint` and `BasicMenu::getPoint` have no `return` after the `switch` (compiler warning C4715, UB if reached).
- `BasicMenu::getPoint` returns `(0,0)` for every index (the real code is commented out). `BasicMenuTests` expects real corner points.
**Suggestion:** compute the corners from `getSpritePartition(0)` and `(8)` (like `containsPoint` does), or remove the function and its test.

### B10 – `PolygonButton` 🟡 3 · Medium
- `class PolygonButton : BaseButton` is **private** inheritance – it cannot be stored in `BaseMenu::buttons` or used polymorphically. Almost certainly meant `: public BaseButton`.
- `setCenter` moves every point *and* calls `buttonShape.setPosition(position)` → the shape is displaced twice when drawn. `getPoint` adds `getOrigin()` (should be `getPosition() - getOrigin()`), and `containsPoint`/`calculateMaxDistanceFromCenter` use the local points and ignore the position. The tests pass only because they use the same convention.
- No `draw()` override → `BaseButton::draw` would print `"BaseButton draw"` every frame.
- `removePoint` replaces the shape with a new `ConvexShape`, losing colour/outline settings and not calling `calculateMaxDistanceFromCenter()`. `addPoint` does not either.
- The test polygon `(0,0),(12,0),(0,12),(12,12)` is self-intersecting (a bow-tie), not a convex polygon.
**Suggestion:** pick one convention (store points in local space, keep position in the transform), use `shape.getTransform().transformPoint(...)` for world points, and call `update()` after every change.

### B11 – `MapCSVExporter` 🟢 2 · Medium
- `saveMap`: the "could not open" check is commented out (`//return false;`) and the function returns `void`; it silently writes nothing.
- The CSV header says `walkable` but the column contains `wall` (1 = wall). Rename the header to `wall` (or write `!wall`).
- `loadMap`: bounds check is `xRow > rows || yCol > cols`; should be `>=` (and also check `< 0`). With `==` it writes outside the vector. It also uses `break` – probably `continue` is wanted.
- `std::stoi` throws on bad data; the exception escapes. Wrap per line and report the line number.
- `loadMap` changes `Tile::wall` but not the grid colours (`gridTriangles`), so the loaded map is invisible until `resize()`. Add a `Grid::loadFromCsv` / `Grid::refreshColors()`.
- Parameters are `std::string&` (non-const) – cannot pass literals. Use `const std::string&`.

### B12 – A\* heuristic and open-set update 🟡 3 · Medium
**Where:** `heuristic()` in `commonFunctions.cpp`, `Organism::calculatePath`.
**Problems:**
1. The heuristic uses the `(xRow, yRow)` values as if they were *axial* hex coordinates. The grid is an *offset* layout (every second row is shifted). Example: `(0,0)` → `(10,5)` gives `15`, the real distance is `10`. The estimate is therefore not admissible and A\* can return a non-shortest path.
2. `dx / abs(dx)` is `0/0 = NaN` when `dx == 0`; it only works because the NaN comparison happens to be `false`.
3. When a better `g` is found for a tile that is already in the open set, only `g` is updated – `previous` and `f` (and the heap position) are not.
**Suggestion:** convert offset → cube coordinates and use `max(|dx|,|dy|,|dz|)`:
```cpp
// "even rows are shifted right" layout (matches Tile::Tile)
int q = col - (row + (row & 1 ? 0 : 1)) / 2;   // verify against your layout
int r = row;
int dist = (abs(dq) + abs(dq + dr) + abs(dr)) / 2;
```
Update `previous`, `g`, `f` together and re-heapify (or push a duplicate entry when using `std::priority_queue`).

### B14 – Mouse handling uses stale / unmapped positions 🟢 2 · Medium
- `Game::update()` calls `pollEvents()` **before** `updateMousePositions()`, so click handlers use `mousePosWindow` from the previous frame. Use `ev.mouseButton.x/y` inside the event handler.
- Pixel coordinates are used directly for the grid. This only works while the window is not resized/fullscreen. Use `window.mapPixelToCoords()` (see A10).
- `MouseWheelMoved` is deprecated in SFML ≥ 2.5; use `MouseWheelScrolled`. The wheel handler currently only snaps the sprite to its tile (placeholder for zooming).

### B15 – Scale sign through `int` 🟢 1 · Low
`int scalingFactorSign = this->sprite.getScale().x;` truncates (0.5 → 0, −0.5 → 0), so the branches `> 0` / `< 0` fail for scaled sprites. The existing comment "should be scale safe for future" is exactly this. Use `const bool mirrored = sprite.getScale().x < 0;` (in `rotateOrganism` and the "stopped moving" branch of `updateSprite`).

### B16 – WASD debug movement 🟢 1 · Low
`Organism::updateMovement` is still called every frame from `Game::updatePlayerObject` (the call has the comment "remove. this is old code"). Pressing W/A/S/D moves the sprite but not the tile, so sprite and logic position desync. Remove the call and the function (parameters are unused).

### B17 – `Grid::transform` is never applied 🟡 3 · Medium
`setGridLocation`, `moveInDirection`, `moveInDirectionWithSpeed` change `transform`, but `Game::render` draws the vertex arrays without it, and `getTileAtPosition` also ignores it. `Grid::resize` rescales tile centres relative to the origin (0,0) instead of the grid offset, while `getTileAtPosition` uses a hard-coded `100.f` offset → picking is wrong after `resize`.
**Suggestion:** either remove these functions until camera work starts, or do it properly: draw with `sf::RenderStates(transform)` and convert the mouse with `transform.getInverseTransform()` (see A10 for the cleaner `sf::View` approach). Keep the offset (100) in one constant.

### B18 – `Tile` default constructor / repeated init 🟢 1 · Medium
- `Tile() {}` leaves `xRow`, `yRow`, `radius`, `angle`, `sx`, `sy` uninitialised (used when `vector<vector<Tile>>(rows, vector<Tile>(cols))` is created, then overwritten – but any code path that reads them first is UB). Give every member a default (`int xRow = 0;` …).
- `initializeTileShape` appends to `points` every time it is called; calling it twice gives 12 points and `getPoint(i)` returns the old ones. `points.clear()` first (or `points.assign(6, …)`).
- `Tile::getPoint` has a `cout` after `throw` (unreachable).
- `Tile::displace` uses `cos(PI * 18 / 180.0)` with a literal 18 instead of `construcangle`.

### B19 – Fullscreen toggle 🟢 2 · Medium
`toggleFullScreen` calls `window->create(...)` with a different title (`"Game"` vs `"my first game"`), a different style (`Style::Default` vs `Titlebar | Close`), and `getDesktopMode()` which makes the window larger than the 1900×1000 the grid/menu were laid out for. The pause menu is not re-centred, and settings such as `setFramerateLimit` / VSync are lost (re-apply them after `create`). Put the window creation in one function `createWindow(bool fullscreen)` used by both `initWindow` and `toggleFullScreen`, and use a view (A10).

### B21 – FPS division by zero 🟢 1 · Low
`1.f / dt` with `dt == 0` → `inf`, which poisons `smoothedFPS` for many frames. Guard with `if (dt > 0.f)`. Initialise `smoothedFPS` with the first measurement instead of `0` so the number does not need seconds to "warm up".

### B22 – `StorageContainer::initTextureSheet` 🟢 1 · Low
The texture is loaded twice (the second `if (!texture.loadFromFile(...))` can never be reached with a different result). In `pointInSprite` the line `mouesInSpriteBool = false;` after `return false;` is unreachable. Remove the second load; set the flag before returning.

### B25 – Hover colour is not reset 🟢 1 · Low
`BasicMenu::isHovered` only forwards to the buttons when the mouse is inside the menu. If the mouse leaves quickly, a button keeps the red hover colour. Always forward (or reset colours when outside).

### B26 – `BasicMenu::setMenuPosition` 🟢 2 · Medium
- X position uses `getSize().y * scale.x` (should be `.x`), and uses `getTextureRect().getPosition()` (position inside the *texture*) rather than the on-screen position.
- All buttons get the same position; `placementY` is declared but never used; the inner `position` shadows the parameter.
- In `Game::initPauseMenu`, `setMenuPosition` is called **before** `initButtons`, so the loop never runs for the first placement.
Create the buttons first (or make the order irrelevant by storing the menu position and applying it in `initButtons`).

### B27 – Sprite movement is timer dependent and drifts 🟡 3 · Medium
`Organism::updateSpriteLocation` moves the sprite by `speed / timeSteps` every time `interTileTimer` passes `interTileTime/timeSteps` and then **restarts** the timer, throwing away the remainder. A frame that takes longer than a step still only moves one step, so the sprite and the logical tile position drift apart (`updatePosition` snaps the sprite to the tile centre once per `interTileTime`). The vector `speed` is allocated every frame.
**Suggestion:** store `startPos`, `endPos` and `t = elapsed / interTileTime`; set `sprite.setPosition(lerp(startPos, endPos, t))`. This is frame-rate independent and has no drift. (Matches the TODO "add delta time"; see A5.)

---

## 4. Performance ⚡

### P1 – `includesTile` copies the vector 🟢 1 · High
`bool includesTile(std::vector<Tile*> set, Tile* object)` takes the vector **by value**. During A\* it is called for every neighbour of every expanded node on `closedSet` (up to thousands of entries) and on the heap, so each call copies the whole vector. Change the signature to `const std::vector<Tile*>&` – a one-word change that removes most of the cost.
Also: it compares `xRow/yRow` of both tiles; comparing the pointers (`set[i] == object`) is enough and faster. (`includes(std::vector<Tile>&, Tile&)` is unused – delete.)

### P2 – Open/closed set lookups are O(n) 🟡 3 · High
After P1, `includesTile` is still a linear search → A\* is O(n²). Better:
- add `enum class State { None, Open, Closed }` (or two `bool`s) to the search data, and check the flag instead of searching;
- use `std::priority_queue<std::pair<float, Tile*>, …, std::greater<>>` (lazy deletion: push a new entry whenever `f` improves, skip stale entries on pop) instead of the hand-written `Min_heap` with its `nullptr` sentinel, `latestInsertedIndex` and `changeFValue`;
- or keep `Min_heap` but store the heap index in the node (`heapIndex`) so `changeFValue` needs no search.
This also removes the sentinel problem from B1. `Min_heap::insert` calls `swim` with the *old* `f` before `changeFValue` sets the new one, and relies on the side-effect `latestInsertedIndex` – fragile. `changeFValueIndex` is an empty stub returning `0`.

### P3 – Copy of neighbours 🟢 1 · Medium
`std::vector<Tile*> neighbors = current->neighbors;` in `calculatePath` copies for every expanded tile. Use `const auto& neighbors = current->neighbors;`.

### P4 – `Tile` is far too big 🟡 3 · Medium
With 58×62 = 3596 tiles every `Tile` contains: an `sf::ConvexShape hexagon` (only used by the unused `Tile::display`), an `sf::Text coordinateText` (only used by the unused `initializeText`/`displayGridCoordinates`), two `std::vector`s (`points`, `boundingBoxIndex`), a `std::vector` of neighbours, a `double PI` per object, copies of `r_1`, `r_2`, `construcangle`, `midx`, `midy`, … Rendering already uses the `VertexArray`s in `Grid`.
**Suggestion:** remove `hexagon`, `coordinateText`, `moveTile`, `display`, `isMouseInTile`, `isMousePressedInTile`; make `PI`, `r_1`, `r_2`, `construcangle` `static constexpr` (or a shared `HexMetrics`); store `points` as `std::array<sf::Vector2f,6>`; store the bounding box as 4 floats (computing it from 6 points is trivial) instead of index vectors; use `std::array<Tile*, 6>` plus a count for neighbours. This reduces memory and construction time a lot (and `grid[i][j] = Tile(i,j)` stops allocating).

### P5 – `copyToImage()` on every click 🟢 2 · Medium
`StorageContainer::pointInSprite` and `BasicButton::pointInsideSprite` copy the **entire texture** from GPU to CPU for each call (the comment says "only done once", but `rightMouseClickExecution` does it on every right-click). Load an `sf::Image` once (`image.loadFromFile`) next to the texture and keep it, then `image.getPixel(x,y).a`. Also: the two functions are copy-paste duplicates (C2).

### P6 – Console output 🟢 1 · Low
`std::cout` on every mouse event, every scroll, "got to here", `"Grid size updated"`, `"sprite pressed"`; `std::endl` flushes (in `Tile::initializeNeighbors(Game&)` – once per tile – and `StorageContainer`). Console output is slow on Windows. Remove, or guard with a `debugModeActivated` flag / logger (C9). Use `'\n'` instead of `std::endl`.

### P7 – Frame limit / VSync 🟢 1 · Medium
`setFramerateLimit(144)` is commented out, so the game loop spins at 100 % of a CPU core. Use `window->setVerticalSyncEnabled(true)` (and re-apply after `create`, see B19). Keep the limit off only while benchmarking.

### P8 – Duplicate vertex building in `Grid` 🟢 2 · Low
`initGrid` and `resize` contain the same loop that fills `gridTriangles`/`gridLines`. Put it in a private `rebuildVertices()`. The index maths (`tileIndex * 18`, `* 12`) is repeated in the hover functions – add helpers `triangleStart(row,col)`, `lineStart(row,col)` and constants `kTrianglesPerTile = 18`, `kLineVerticesPerTile = 12`. Also, `Grid::getTileAtPosition`'s `grid[0][0]` access crashes for a default-constructed (empty) `Grid`.
Wall/occupied colours are only applied at build time: when a tile becomes `occupiedByOrganism` (green in `getFillColor`) the vertex colours are not updated. Add `Grid::refreshTileColor(row,col)`.

### P9 – Mouse picking every frame 🟢 2 · Low
`Grid::update` runs `getTileAtPosition` (trig functions, candidate vector, polygon test) every frame. Cache the last mouse position and skip the work if it did not change. `cos/sin` of the constant `construcangle` can be computed once (constexpr). The `std::vector<Tile*> candidates` can be a small fixed array.

### P12 – Fonts and textures per object 🟡 3 · Medium
Each `BaseButton` owns an `sf::Font` loaded from disk; `Tile::initializeText` builds a local `sf::Font` (destroyed at the end of the function while the `sf::Text` still points to it – a dangling reference if it were ever called); `Game` loads `ARIAL.ttf` separately. Use the new `FontManager` / `TextureManager` (see A2) so each file is loaded once.

### P13 – `resetPathfinding` resets all tiles 🟢 2 · Low
It loops over the entire grid to clear `previous/g/h`. Cheap at this size (3.6k tiles) but scales badly; instead remember the visited tiles (you already have `closedSet` + the open heap) and reset only those – this also removes the need for `Organism` to hold a pointer to the whole grid (the TODO in `Organism.h`/constructor).

### P11 – Pass-by-value of heavy types 🟢 1 · Low
`BasicButton::getButtonTexture()` returns `sf::Texture` **by value** (a GPU texture copy), `getButtonSprite()` returns a sprite copy, and `setButtonTexture(sf::Texture)`, `initButtonShape(sf::RectangleShape)`, `setButtonShape(sf::RectangleShape)`, `buttonInsideMenu(sf::RectangleShape)`, `BaseMenu::initButton(BaseButton)` (also slices the object) take heavy objects by value. Use `const T&` / return `const T&` as your own `PointersAndReferenceGuide.md` recommends. Also `std::string` parameters → `const std::string&` (or `std::string_view`) and `std::vector<int>` in `calculateSpriteOffsetsAtIndices` → `std::initializer_list<int>` / `const&`.

---

## 5. Cleanliness / maintainability 🧹

### C1 – Dead code to remove 🟢 2 · Medium
Safe to delete after a quick "Find All References" check:

| Item | Note |
|---|---|
| `Tile::initializeNeighbors(int,int,Game&)` | Unused duplicate; the only reason `Tile.cpp` includes `Game.h` and `Tile.h` forward-declares `Game` |
| `Tile::display`, `moveTile`, `isMouseInTile`, `isMousePressedInTile`, `initializeText`, `displayGridCoordinates`, `coordinateText`, `hexagon`, `mouseIsInTile`, `mousePressedTile` (partly used by A\*), `tileInWindow` | Replaced by the vertex arrays in `Grid` |
| `commonFunctions::includes(vector<Tile>&, Tile&)` and the big commented-out `Min_heap` in `commonFunctions.cpp` | Duplicate of `Heap.cpp` |
| `Min_heap::changeFValueIndex` | Empty stub |
| `Game`: `updateGrid`, `updateMouseToGrid`, `chooseDirectionOfGridMovement`, `moveGrid`, `switchWindowMode`, `deleteLevel`, `initialFrame`, `start_time`, `end_time`, `clock`, `timer`, `fps`, `tile`, `enemy`, `transform`, `gridOffset`, `tileSizeFactor`, `mapHelper`, `detectedTileByMouse`, `lastDetectedTileByMouse`, `mouseToGrid` (declared, not defined) | Unused or empty |
| `GameModes.h` (`GameMode` enum) | Unused – or start using it for pause/play (A6) |
| `Item.cpp`, `AssetManager.*`, `FontManager.cpp` | Empty. Either implement or leave out of the project |
| `TextureManager::loadTexture`, `unLoadTexture`, `containsTexture`, `getTexturePairAtIndex`, `FontManager::getFont/removeFont/containsFont`, `BasicButton::setButtonText` | **Declared but not defined** → linker error the moment someone calls them |
| `Organism`: `movementTimer`, `movementDuration`, `initialFrame`, `runPathfinding`, `rows`, `cols`, `lastSpriteIndexX/Y`, `updateMovement` | Unused or replaceable |
| `BaseButton::draw`, `setPosition`, `setSize`, `isHovered`, `BaseMenu::initButton*`, `closeMenu`, `openMenu`, `resizeMenu`, `calculateCenter`, `getCenter` | "Placeholder" bodies. Make them pure virtual (`= 0`) or delete them so you get a compile error instead of silent no-ops |
| Large commented-out blocks (`BasicMenu`, `Game::updateGrid`, `BasicMenu::calculateCenter`, …) | Git history remembers them |

### C2 – Duplicated code 🟡 3 · Medium
| Duplicate | Suggestion |
|---|---|
| Two `Tile::initializeNeighbors` bodies (~45 lines each) | Delete one (C1). Replace the eight `if`s with a table of offsets for even/odd rows: `static constexpr int even[6][2] = {{0,1},{0,-1},{-1,0},{-1,1},{1,0},{1,1}}; static constexpr int odd[6][2] = {{0,1},{0,-1},{-1,-1},{-1,0},{1,-1},{1,0}};` and loop with a bounds check |
| `Grid::initGrid` / `Grid::resize` vertex loops | P8 |
| `NineSliceComponent::expandUp/Down/Left/RightToPoint` (4 × ~40 almost identical lines) | One private helper parameterised by side, or (better) A8 |
| `NineSliceComponent::initSpriteOffsets` (9 branches) | Compute with two nested loops from the column widths/row heights |
| `StorageContainer::pointInSprite` / `BasicButton::pointInsideSprite` | One free function `bool pixelOpaque(const sf::Sprite&, const sf::Image&, sf::Vector2f point)` |
| `BaseButton::initText/initTextSize/initTextColor/initTextPosition` vs `setText/setTextSize/setTextColor/setTextPosition` | Keep only `set*` |
| `Tile::initializeTileShape` with the `if (k == 0) … else if (k == 5)` chain | Table of `{angleStep, radius}` for the 6 points, or compute from the hexagon geometry |
| `Organism::updateSprite` – six near-identical `if` blocks, each re-checking `animationTimer` | Check the timer once at the top, determine a `Direction` enum, then look up `{spriteIndexY, mirrored}` in a table |
| `Game::createLevel` / `loadLevel` | One `promptFilename(const std::string&)` helper |
| `Game::initOrganism` / `Grid::placeOrganism` | Keep one (`Grid::placeOrganism` already validates); pass the texture path as a parameter instead of hard-coding it |

### C3 – Const-correctness 🟢 2 · Medium
Almost all getters (`Tile::getPoint/getCenter`, `Grid::getRowCount`, `BasicButton::getSize`, `UIComponent::getSpriteWidth`, …) and `Tile::operator==` are not `const`. Your own `PointersAndReferenceGuide.md` describes the pattern (`T& get()` + `const T& get() const`) – apply it. Also `int getRowCount()` returns `grid.size()` (`size_t` → `int`), and `rows`/`cols` are stored separately from the vector sizes; keep one source of truth.

### C4 – Header hygiene 🟢 2 · Medium
- Nearly every header includes `<SFML/Graphics.hpp>`, `Window`, `System`, **`Audio`**, **`Network`**. Audio and Network are not used anywhere (the project still links against both). Include only the module needed, or just `Graphics.hpp`; this makes compile times shorter and the link line smaller (R1).
- Circular/heavy includes: `commonFunctions.h` includes `Game.h` only to get `Tile`; `Grid.h` includes `Organism.h` (for `placeOrganism`); `Tile.cpp` includes `Game.h`; `Game.h` includes everything. Forward declare (`class Organism;`) in headers, include in `.cpp`.
- Duplicates: `<iostream>` twice in `Grid.h` and `Tile.h`, `<vector>` twice in `StorageContainer.h`; `<cstdlib>`/`<ctime>` in `Tile.h` without use. `#pragma once` in `Test.cpp` is meaningless. Missing includes that only work by luck: `<memory>` (`BaseMenu`), `<stdexcept>` (`UIComponent`, `BaseButton`, `Grid`, `Heap`).
- Consider a precompiled header (`pch.h`) for the SFML headers.

### C5 – Magic numbers 🟢 2 · Medium
`100` (grid offset – in `Tile::midx/midy` **and** hard-coded in `Grid::getTileAtPosition`), `3.14159265f` (use `std::numbers::pi_v<float>` in C++20 or one `constexpr`), `18` (construction angle – literal and `construcangle`), `30` (% walls), `58`/`62`/`1900`/`1000` (grid and window size), `45×62` and `45×63` (sprite frame; `Organism::initSprite` and `StorageContainer::initSprite` disagree), `7` (animation frames), `20` (`timeSteps`/`movementPoints`), `0.25f` (FPS update), colours. Collect them in a `Config.h`/`constexpr` namespace.

### C6 – Typos / naming 🟢 2 · Low
`currerntPosition` (→ `currentPosition`), `mouesInSpriteBool`, `spriteBoarder`/`getSpriteBoarder`, `togleState`, `interTile*`, `Initilazation`, `tempoary`, `lenthOfLeftSkewedVector`, `construcangle`, `xRow`/`yRow` (`xRow` is the *row* and `yRow` the *column* – confusing next to the `x`/`y` pixel coordinates; use `row`/`col`), `Min_heap` (→ `MinHeap`). File names mix `baseMenu.h` and `BasicMenu.h`. Use the IDE's *Rename* (F2) to change them safely, one at a time.

### C7 – Public data members 🟢 2 · Medium
`Game` (almost everything is public), `Tile` (`wall`, `f/g/h`, `neighbors`, …), `StorageContainer` (`currerntPosition`, `inventory`), `BasicButton::buttonPressedBool`. Move to `private` with accessors; this is what makes later refactors (A1, A3) possible.

### C8 – Encoding and language 🟢 2 · Low
Comments such as `m�l delta-time`, `s� l�nge der findes et venstre barn`, `declare objects for test�ng` show corrupted characters (the file is saved as Windows-1252 but opened as UTF-8, e.g. in VS Code). Save all files as UTF-8 (Visual Studio: *File → Advanced Save Options*; VS Code: *Reopen with Encoding → Western (Windows 1252)* then *Save with Encoding → UTF-8*). Comments are a mix of Danish and English – pick one.

### C9 – Logging 🟢 2 · Low
Replace the scattered `std::cout` with `LOG_DEBUG(...)` that is compiled out in Release or switched by `debugModeActivated`.

### C10 – Smaller observations 🟢 1 · Low
- `Game::~Game` + `new sf::RenderWindow` → `std::unique_ptr<sf::RenderWindow>` or a plain member. As written, copying a `Game` would double-delete the window (rule of 3).
- `Tile::previous = NULL` → `nullptr`.
- `Game::initOrganism` throws if the tile is occupied but *sets `wall = false`* on the tile first; it silently changes the map.
- `Game::running()` – `const bool` return type is pointless (C11).
- `Organism::playerPosition` is an index into the path; rename `pathIndex`.
- `StorageContainer::initVariables()` is `virtual` and `Organism::initVariables()` repeats its body instead of calling the base version.
- `inventory` is `std::vector<Item*>` with unclear ownership (the test uses stack objects, `dropItem` never deletes). Use `std::vector<std::unique_ptr<Item>>`, or value semantics if items are not polymorphic.
- `BaseMenu::setButtonMethod` compares `int` with `size_t` (signed/unsigned warning).

### C11 – `const bool running() const` 🟢 1 · Low
Write `bool running() const`.

### C13 – Directions as numbers and big `if` chains 🟡 3 · Medium
`spriteIndexY` 0–3 plus the sign of the x-scale encode 8 directions. Introduce `enum class Direction { E, SE, S, SW, W, NW, N, NE }` with a lookup table `{row, mirrored}`, and derive the direction from the neighbour index of the next path tile (the hex neighbours are always one of 6 – no need to compare pixel coordinates `midx/midy`). `updateSprite`, `rotateOrganism` and the idle pose all shrink to a few lines.

### C15 – Initialise all members 🟢 1 · Medium
`Organism::rows`, `cols`, `playerPosition`; `Grid::rows/cols/dirVecBuffer/…pair`; `Tile` (see B18); `Game::ev`, `window`, `videomode`, `fps`; `UIComponent::currentFrame`. Giving every member a default initialiser (`int rows = 0;`) removes a whole class of hard-to-find bugs.

### C16 – Random walls inside `Tile`'s constructor 🟢 2 · Medium
`Tile(int x, int y)` calls `rand()` and makes ~30 % of tiles walls. Problems: (a) a constructor with a random side effect, (b) `srand` is never called, so *every run produces the same map* (probably not intended; if it is, document it), (c) tests such as `declareTestGrid(n)` get random walls, (d) the player start tile is forced open without a guarantee that a path exists.
Move this to `Grid::generateRandomWalls(float density, unsigned seed)` using `<random>` (`std::mt19937`), and let the caller decide. Optionally flood-fill from the start tile and remove isolated pockets.

---

## 6. Architecture 🏗️

### A1 – Stable tile identity 🟠 4 · Medium
`Tile::neighbors`, `Tile::previous`, `StorageContainer::currerntPosition`, `Organism::grid`, `Tile::organismInTile` are raw pointers into `vector<vector<Tile>>`. They stay valid only as long as the vectors are never resized or *copied*. Examples that already bite: `declareTestGrid` in `Test.cpp` copies the grid out of a local `Grid` (neighbour pointers then point into a destroyed object); `Game` does `grid = Grid(rows, cols)` (move assignment – works because heap buffers are moved, but only by luck of the implementation); copying a `Grid` anywhere silently creates a grid whose neighbours point to the *original*.
**Suggestion:** use a flat `std::vector<Tile>` with index `row * cols + col`, and give `Tile` an `int id` instead of pointers (`std::array<int,6> neighbors`). Delete the copy constructor of `Grid` (or implement it) so mistakes become compile errors. `Tile::organismInTile` is never cleared when the organism leaves – either maintain it or remove it and keep only `occupiedByOrganism`.

### A2 – Rule of 0/3/5 for SFML-holding classes; finish the managers 🟡 3 · High
`sf::Sprite` stores a *pointer* to its `sf::Texture`; `sf::Text` stores a pointer to its `sf::Font`. `UIComponent`, `StorageContainer` (→ `Organism`), `BasicButton`, `BaseButton` hold both the sprite/text **and** the texture/font as members. When such an object is copied or moved (`playerObject = Organism(&grid)` in `Game`, `BasicButton(sf::RectangleShape)`, returning by value) the copy's sprite keeps pointing at the **old** object's texture → dangling pointer / white square. It works today only because the temporary has no texture yet.
**Suggestion:** finish the (still untracked) `TextureManager` and `FontManager` and keep textures/fonts there; objects only hold `const sf::Texture*`/`const sf::Font*` (or references). **Important:** `TextureManager` stores `std::vector<std::pair<std::string, sf::Texture>>` – when the vector grows, the textures are moved and every sprite pointing to them dangles. Use `std::unordered_map<std::string, std::unique_ptr<sf::Texture>>` (or `std::map`), which keeps addresses stable. Look up by name in O(1) instead of a linear search; `getTexture` should take `const std::string&`. Until then, delete copy operations of those classes (`= delete`) so accidental copies fail at compile time.

### A3 – Separate data/logic from rendering 🔴 5 · Medium
`Tile` mixes geometry, game state, pathfinding data (`f,g,h,previous`), and SFML objects; `Organism` mixes pathfinding, animation, input and sprite; `Grid` mixes map data, vertex arrays, mouse picking. As a result nothing can be tested without SFML and the `Test` project has to link the whole graphics stack.
**Suggestion (incremental):** (1) `HexMap` – pure data + neighbour/walkability/coordinate maths, no SFML types except maybe a tiny `Vec2`; (2) `Pathfinder` that works on `HexMap` (A4); (3) `GridRenderer` that owns the vertex arrays and reads from `HexMap`; (4) `Organism` = state + `Pathfinder` result + animation component. Start with (1) and (2); they give the biggest testing benefit.

### A4 – Pathfinding in its own class 🟠 4 · Medium
`Organism::calculatePath` is a 60-line method that owns the open set, closed set, the loop, reconstructing the path and setting animation flags (`moving = true`). The search state (`f,g,h,previous`) lives inside every `Tile`, so two organisms cannot search at the same time and every search must reset all tiles.
**Suggestion:** `class Pathfinder { std::vector<Path> find(const HexMap&, int from, int to); }` with its own arrays `g[], previous[], state[]` sized to the map and a reusable "search id" stamp to avoid clearing. Return `std::optional<std::vector<int>>` (empty when unreachable – also fixes B1). Later: bidirectional search / time-slicing over frames (your TODO), movement-point limit as a search cut-off (`movementPoints` is currently only checked while walking), and different tile costs.

### A5 – Delta-time game loop 🟠 4 · Medium
Several `sf::Clock`s (`fpsClock`, `clock`, `timer`, `moveTileTimer`, `interTileTimer`, `animationTimer`, `fpsUpdateClock`) are used independently, and animation/movement is partly frame-based. Create **one** `sf::Time dt = clock.restart()` per frame in `main`/`Game::update(dt)` and pass it to everything. For gameplay logic consider a fixed time step (accumulator) with rendering interpolation. This is the first TODO in `Game.h` and fixes B27, B21 and the "initialFrame should be time dependent" comment in `Organism.h`.

### A6 – `Game` is a "god class" 🔴 5 · Medium
`Game` owns window, input, FPS display, level I/O, grid, menu, player and debug mode; its member list is mostly public. Suggested split: `Application` (window + loop), `InputHandler`/event dispatch (translates SFML events to actions), `Level` (grid + entities + save/load), `Hud` (FPS, menus), and a state machine using the existing `GameMode` enum (`Playing`, `Paused`, `GameOver`) so that pausing really pauses (currently opening the menu does not stop the organism). The TODO "class for mousePosition with window/grid coordinates and validity" fits here: a small `struct MouseState { sf::Vector2i window; sf::Vector2f world; std::optional<TileCoord> tile; }`.

### A7 – UI hierarchy 🟠 4 · Medium
- `BasicMenu : public BaseMenu, public NineSliceComponent` is multiple inheritance of "is a menu" and "is drawn with nine slices". Prefer composition: `Menu` has a `NineSlice background` and a list of widgets.
- `UIComponent` (sprite owner), `BaseButton` (text owner + callback), `BasicButton` (rectangle), `PolygonButton`, `BaseMenu` all have "placeholder" virtuals. Define a small abstract `Widget` interface (`contains(point)`, `handleEvent(sf::Event)`, `update`, `draw`) and let menus forward events to widgets.
- Input should be routed UI-first (B3) and the menu should own hover/pressed/disabled button state (changing text colour in `isHovered` is a hard-coded visual).
- `BasicButton` semantic inconsistency: the constructor `(x, y, w, h)` and `initButtonShape` treat `x,y` as the **centre**, `initButtonShape(RectangleShape)` treats the position as top-left, `getButtonPosition()` returns top-left. Document or unify (it is probably why the tests in T1 look inconsistent).
- `PolygonButton::containsPoint` has a hand-made ray-casting test and `Grid::getTileAtPosition` has another – use one shared `pointInPolygon` function.

### A8 – Rewrite `NineSliceComponent` 🟠 4 · Medium
The current implementation updates each slice incrementally while the mouse drags (expanding "up to a point"), keeps separate `spriteOffsets`, `spritePartitions` (debug rectangles) and `subSprites`, uses `scalingFactorSafety = 0.01` as a fudge to hide gaps, and throws on many getter calls per frame. Because the result depends on the order of calls, it is hard to reason about and was the source of B7.
**Suggestion:** store only the target rectangle (`sf::FloatRect bounds`) and the slice borders (left/right/top/bottom in texture pixels). For drawing, compute the 9 destination rectangles from `bounds` every time the size changes (corners fixed size, edges stretched, centre stretched) – ~40 lines, no offsets, no safety factor. Better still, put all 36 vertices in one `sf::VertexArray` (1 draw call, no per-frame sprite state). Dragging then only does `setBounds(...)`. Keep `initSprites/Partition` as the "slice definition". Keep the debug overlay as an optional draw function.

### A9 – Level save/load without blocking the loop 🟡 3 · Medium
`Game::createLevel` / `loadLevel` block the window on `std::getline(std::cin, …)`. While waiting for console input the window freezes ("not responding"). The calls to `mapHelper.saveMap/loadMap` are currently commented out, so the feature is only half done.
**Suggestion:** use `sf::Event::TextEntered` to type a filename in an in-game text box (could be a `BasicMenu`), or a native file dialog; show errors using `MapCSVExporter`'s return value (B11); after load call `Grid::refreshColors()`; save the grid dimensions in the CSV header and validate on load (a 10×10 file loaded into 58×62 currently silently fills the corner).

### A10 – Camera / `sf::View` 🟠 4 · Medium
Instead of `Grid::transform`, `resize`, hard-coded offsets and raw pixel coordinates: use one `sf::View` for the world (grid, units) and the default view for the UI (menu, FPS text). `window.mapPixelToCoords(mouse, worldView)` gives correct world coordinates after resize, zoom, scroll and fullscreen, and `getTileAtPosition` can stay unchanged. Implementing the grid movement (`moveGrid`, edge scrolling) and zoom (`MouseWheelScrolled`) then becomes `view.move(...)`/`view.zoom(...)`, and `Grid::resize` / `Tile::updateTileSize` / `Grid::moveInDirection*` (and B17) can be deleted.

---

## 7. Build / project / repository 🔧

### R1 – `Release|x64` has no SFML libraries 🟢 1 · Medium *(verify)*
In `simple game.vcxproj` the `Release|x64` `ItemDefinitionGroup` has no `AdditionalDependencies` (Debug|x64 lists the `-d` libs, Release|Win32 lists the release libs). A Release x64 build will probably fail with unresolved SFML symbols. Also check whether `External\lib` contains only 64-bit libraries – if so, the `Win32` configurations cannot link either, and could be removed.
Also, the project links `sfml-audio` and `sfml-network` although nothing uses them (C4).

### R2 – Tests compiled into the game 🟢 2 · Medium
`Test.cpp`, `BasicButtonTests.cpp`, `PolygonButtonTests.cpp`, `BasicMenuTests.cpp` are part of the game project. `ExcludedFromBuild` is only set for the *Win32* configurations; on `x64` configurations the test sources are compiled into the game as well (harmless because of `#ifdef TEST_MODE`, but wasteful and confusing). `main.cpp` is also only excluded for `Debug-Test|Win32`. Best: a separate `tests` project (static library for game code + test executable) – see T6.

### R3 – Compiler settings 🟢 1 · Medium
No `LanguageStandard` is set (MSVC default is C++14). Set `stdcpp17` or `stdcpp20` (enables `std::numbers`, `std::optional`, structured bindings, `std::string_view`, …). Raise warning level to `/W4` – it will reveal missing returns (B9), signed/unsigned comparisons, `float`→`int` conversions (e.g. `sf::IntRect subRect(tempX, tempY, …)` with floats in `NineSliceComponent::initSprites`) and unused variables. Add `/MP` for parallel compilation. `CharacterSet` is MultiByte – consider Unicode.

### R4 – Repository hygiene 🟡 3 · Low
SFML headers, `.lib`/`.pdb`/`.dll` files (≈ 50 binaries, `External/…`, root `*.dll`) are tracked in git. This makes the repo large and hard to update. Alternatives: vcpkg (`vcpkg install sfml`), NuGet, or CMake `FetchContent`. Make sure `.gitignore` covers `Debug/`, `Debug-Test/`, `x64/`, `.vs/`, `*.user`, `*.pdb`, and `session-state/`.

### R5 – Build from VS Code 🟡 3 · Medium
`.vscode/tasks.json` only has the generated "clang build active file" tasks – they compile one file and cannot build this multi-file project with SFML. Since you plan to read this in VS Code: add a `CMakeLists.txt` (with `find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)` or `FetchContent`) and use the *CMake Tools* extension. A CMake project also solves R2 (separate test target) and can be opened in Visual Studio ("Open Folder"). Remember the asset folders (`Fonts`, `Textures`) must be next to the working directory (R8) – add a post-build copy step.

### R6 – README 🟢 1 · Low
`README.md` says Visual Studio 2017; the project uses toolset `v145` (VS 2026) and SFML 2.x. Add: required SFML version, how to build, how to run tests (`Debug-Test` configuration), the working-directory requirement, and the controls (Esc quit, Tab menu, Left Shift decompose menu, F1 fullscreen, left click move, right click rotate, C / L level save/load).

### R8 – Asset paths 🟢 1 · Low
Assets are loaded with relative paths (`"Fonts/ARIAL.ttf"`, `"Textures/Menu/pauseMenu.png"`), so the game only works when started from the project directory. The repository file is named `ARIAL.TTF` but the code asks for `ARIAL.ttf` – fine on Windows, breaks on case-sensitive systems (Linux/macOS/WSL, CMake builds on CI). Fix the case, and define the asset root in one place (`constexpr const char* kAssetDir`).

---

## 8. Tests 🧪

### T1 – Probably out-of-date tests 🟢 2 · Medium *(not run)*
- `BasicMenuTests::getBasicMenuPointsTest` expects real corner points, but `BasicMenu::getPoint` returns `(0,0)` (and `initBasicMenuByRectangleShape` only sets the centre) → fails.
- `BasicButtonTests` (`getBasicButtonValuesTest`, `setBasicButtonPositionTest`) expect `getButtonPosition()` to equal the constructor's `x, y`, but `initButtonShape` stores `x - width/2` (centre semantic) → likely fails (the files are modified but uncommitted, so this may be work in progress).
- `PolygonButtonTests` uses a bow-tie polygon (see B10).
Run the `Debug-Test` configuration and fix or delete each failing test; decide the intended semantics for `BasicButton` position first (A7).

### T2 – Wrong assertions 🟢 1 · Medium
- `storageRemovalTest`: `if (first != 4 && second != 3 && third != 2)` – with `&&` the test only fails if **all** are wrong; should be `||`.
- `mouseInGridDetectionTest`: `if (estimated[i] != expected[i] && sizes equal)` – an unusual combination; compare sizes first and separately. The "outside the grid" loops test `i == gridDim`/`j == gridDim`, which can never be true inside `for (i < gridDim)` (should be `gridDim - 1`), so the lower and right edges are never tested; and `else if` means corner tiles only test one side.
- `createMapTest` expects `wall` while the header says `walkable` (B11).
- Floating-point values are compared with `!=`/casts to `int` (`(int)heap[i]->f`). Use a tolerance for floats.

### T3 – Tests depend on a file and on each other 🟢 1 · Low
`loadMapTest` only works if `createMapTest` ran earlier (shared file `testMapCreationTest.csv`, created in the working directory and never removed). Let each test write its own file into a temp directory (`std::filesystem::temp_directory_path()`) and delete it afterwards.

### T4 – `declareTestGrid` 🟢 2 · Medium
It constructs a local `Grid`, **copies** `getGrid()` into a new vector and returns it; the copied tiles' `neighbors` pointers point into the destroyed `Grid`. Heap tests do not use neighbours, so nothing crashes yet, but any test that does would read freed memory. Return the `Grid` itself (or build tiles directly with `Tile(i, j)`), and set `wall = false` explicitly (random walls, C16).

### T5 – Missing tests 🟢 2 · Medium
Add tests for: unreachable target (B1), path avoiding walls (listed in the `Test.cpp` TODO), `delMin` with several elements (also a TODO), heuristic values on the offset grid (B12), `Tile` neighbour counts at corners/edges for even and odd rows, `loadMap` with out-of-range coordinates / malformed lines, `BasicMenu` closed-menu click (B3), `Grid::getTileAtPosition` after hovering outside (B2).

### T6 – Use a framework 🟡 3 · Medium
`runTest` + `throw std::runtime_error` is a good start, but a framework (Catch2, doctest or GoogleTest; or Visual Studio's *Native Unit Test* project) gives `REQUIRE_EQ`, readable failure messages, test filtering, XML output for Test Explorer, and removes boilerplate like the manual list in `main()` (easy to forget a test). Put the tests in their own project (R2).

---

## 9. Existing comments and TODOs – still valid or outdated?

| Where | Comment | Status |
|---|---|---|
| `Game.h` TODO | "consider only to clear the part that is necessary…" | ⚠️ **Misleading.** SFML windows are double-buffered; you must clear and redraw the whole frame each time. If you want fewer updates, cache static content in a `sf::RenderTexture`/`VertexArray` (already done for the grid) |
| `Game.h` TODO | "add delta time" | ✅ Still valid → A5 |
| `Game.h` TODO | "Introduce debug mode while program is running" | ⚠️ Half-done: `debugModeActivationSwitch` exists but is never called and its condition is impossible (B4) |
| `Game.h` TODO | "class for mousePosition…" | ✅ Valid → A6 |
| `Game.cpp` "Notes to self" about `new`/`delete` and smart pointers | ✅ Valid; the one `new` (the window) should become `unique_ptr`/member (C10) |
| `Game.cpp` "make update counter…" | ❓ Unclear what it refers to; remove or elaborate |
| `Game.cpp` `initOrganism` "temporary" | ✅ Still temporary, duplicates `Grid::placeOrganism` (C2) |
| `Game.cpp` `moveGrid`/`chooseDirection…` | ⚠️ Empty stubs; `chooseDirectionOfGridMovement` contains `if (mousePos.x) {}` |
| `Tile.h` TODO "global list of points … same point calculated up to 3 times" | ✅ Valid in principle, but each tile's six points are computed **once** in `initializeTileShape`; the real waste is P4 |
| `Tile.h` "std::vector<Tile*> neighbors… why not just a normal vector of tiles and then pass by reference?" | ✅ Answer: references can't be stored in a vector and copies would break identity. Index/id based neighbours (A1) is the better alternative |
| `Tile.h` `midx` "should be called offset" | ✅ Valid (C5/C6) |
| `Tile.cpp` `moveTile` "should be removed" | ✅ Valid (unused) |
| `Tile.cpp` `isMouseInTile` "really expensive to run each frame" | ✅ True, but it is also unused now → remove |
| `Tile.cpp` `initializeNeighbors(Game&)` "no need to pass the game…" | ✅ Valid – delete the overload |
| `Organism.h` TODO "make pathDirection bidirectional" | ✅ Valid optimisation (A4); fix B1/B12/P1/P2 first |
| `Organism.h` TODO "just pass the initial tile" | ✅ Valid → P13 / A4 |
| `Organism.h` "should be timeDependent and not frameDependent" | ✅ Valid (A5) – note it's actually timer-dependent already; the real issue is B27 |
| `Organism.h` `movementDuration = 2.f; // fx 250 ms per tile` | ❌ Outdated/contradictory, and the variable is unused (`interTileTime = 1.f` in `StorageContainer` is what counts) |
| `Organism.cpp` "notes to self: you can move down… crashes" | ❓ Probably outdated – the current code resets pathfinding on every new click. Re-test; if it no longer happens, delete the note |
| `Organism.cpp` `updateSpriteLocation` "figure out why it is necessary to say * 2" | ❌ Outdated – there is no `* 2` any more |
| `Organism.cpp` `updateMovement` "remove. this is old code" (in `Game.cpp`) | ✅ Valid → B16 |
| `Organism.cpp` `rotateOrganism` "should be scale safe", "make switch statement" | ✅ Valid → B15 / C13 |
| `StorageContainer.cpp` TODO "mouseInSprite … rename to pointInSprite" | ⚠️ Renamed already; remaining part: `mouesInSpriteBool` is set but never read → remove |
| `StorageContainer.h` "b�r ikke v�re en pointer. Test fejler muligvis." | ✅ Valid (ownership of `Item*`, C10) |
| `StorageContainer.cpp` "pointInSprite can be optimized as the conversion to img is very heavy but is alright since it is only done once" | ❌ Not true – done on every right-click → P5 |
| `UIComponent.cpp` "method should be virtual so it can be overridden" | ❌ Outdated – `draw` already is `virtual` |
| `UIComponent.cpp` "this should be removed" (draws red border) | ✅ Valid – the border is always drawn; use `showSpriteBoarder` (which exists but is never used) |
| `UIComponent.h` commented-out virtual destructor | ✅ Should be enabled → B8 |
| `BaseButton.h` "Just by redefining containsPoint you can make a button of any shape" | ✅ True, but `PolygonButton` can't be used that way until the inheritance is fixed (B10) |
| `BasicMenu.h` TODO "MenuShape does not make sense as we already have spriteBoarder" | ⚠️ Mostly done (menu shape code is commented out) → remove the leftovers (`menuShape`, `center`, `initBasicMenuByRectangleShape`, `getPoint`) |
| `BasicButton.cpp` "buttonInsideMenu could be generalised to any shape" | ✅ Valid idea; low priority |
| `PolygonButton.cpp` "contains can be implemented by one of the algorithms on Wikipedia" | ✅ Already implemented (ray casting) – comment can go |
| `TextureManager.h` "Later we need to see if no one uses texture then remove it" | ✅ Valid – `std::shared_ptr<sf::Texture>` / reference counting (A2) |
| `Test.cpp` TODO list (path around wall, delMin with multiple elements, split file) | ✅ Valid → T5/T6 |
| `Heap.h` "First element is unused to simplify index math" | ❌ **Outdated and misleading.** The heap is 0-based (`parent = (k-1)/2`); `heap[0]` is a real element, and the `nullptr` is used as an "empty" marker → source of B1 |
| `PointersAndReferenceGuide.md` | ✅ Good rules, but the code does not follow them yet (C3, P11) |
| `README.md` "designed in Visual Studio 2017" | ❌ Outdated (R6) |

---

## 10. Suggested order of work

1. **Crashes and undefined behaviour first (about 1–2 hours in total):** B1, B2, B3, B8, B5, B15, B16, C15. These are small and remove real crashes.
2. **Free speed (minutes):** P1, P3, P6, P7. The A\* search should get noticeably faster just from these.
3. **Correctness of the existing features:** B4, B7, B9, B11, B14, B18, B25, B26, then B12 (heuristic) with tests T2/T3/T4/T5.
4. **Clean-up:** C1 (dead code), C4, C5, C6, C8, R1, R3, R6, R8. With fewer lines the larger refactors are easier.
5. **Medium refactors:** P2 (+ B12/B1 as part of the new open set), A2 (managers and ownership), P4 (slim `Tile`), P5, T6/R2 (test project), R5 (CMake).
6. **Design work when the game grows:** A5 (delta time) → A10 (`sf::View`) → A4/A3 (pathfinder + data/render split) → A7/A8 (UI/NineSlice) → A6 (state machine / split `Game`).

*Tip: do the steps one at a time and commit after each (the working tree already has uncommitted changes in `BaseButton`, `BasicButton`, `BasicMenu`, `Game` and the new Manager files – commit or stash them first so you can always diff your clean-up).*

## 11. Creating objects with the asset manager

1. Change the future `AssetManager::createObject` to construct menus in `std::unique_ptr` at their final address because their sprites refer to their own texture. `Game::pauseMenu` now uses unique ownership.
2. Change registry object definitions to include an object type and construction data at the registry because the factory must select the correct constructor.
3. Change object creation to check the requested type against the registry type at the future factory because mismatches must report an error.
4. Change texture ownership to shared managed resources when needed at the texture manager because sprites must not outlive their textures.

`BasicMenu` copying is disabled. Returning it by value would still require safe move support; unique ownership avoids moving the menu.
