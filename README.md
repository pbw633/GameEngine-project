# GameEngine-project
This project contains the building blocks for a selfmade game engine for an originale fallout game. 
This project was designed in microsot visual studio 2017 and might be upgraded later

## Build dependency

Restore the JSON dependency before building, from the project directory:

```powershell
nuget restore packages.config -PackagesDirectory packages
```

## Object creation

`[objects]` maps an object name to a JSON definition file. `PauseMenu` is defined in `Assets/AssetConstruction/Menus/PauseMenu.txt`. Construct it with caller-owned window information and actions:

```cpp
AssetManager assets;
ObjectFactory::Context context;
context.windowSize = window.getSize();
context.actions["closeWindow"] = [&window]() { window.close(); };
auto menu = assets.createObject<BasicMenu>("PauseMenu", context);
```

Only supply the context values needed by the object. The pause menu can also be created without context: its definition uses a fallback window size of 1900 x 1000 and a menu size of 80% x 60%. Supply `context.windowSize` to use the actual window size instead. You can override either menu dimension in pixels with `context.menuSize` (leave an axis at zero to use the file default). The original texture partitions are retained.

The default Resume button closes the menu. The definition also describes an Exit button with `optionalAction: true`; it is created only when `context.actions["closeWindow"]` is supplied, as in the example. Game owns the window and provides that callback. Other buttons can similarly use named context callbacks; missing non-optional actions are errors. A supplied `closeMenu` callback overrides the default close behavior. Callbacks are copied, and objects they capture must outlive their use. The returned menu owns its texture and buttons, and definition-based button anchors follow the center slice when the menu is dragged or repositioned.

To support another C++ type, register a constructor with `assets.getObjectFactory().registerType<T>(typeName, constructor)`. It receives the definition path and context and returns `std::unique_ptr<T>`. The definition must contain integer `formatVersion: 1` and a matching `type`. Missing names or actions, invalid definitions, unsupported types and requested-type mismatches are reported as exceptions.

## Asset registry

The registry is `Assets/Registry/AssetRegistry.txt`. Paths are relative to the process working directory, normally the project directory. Register named file paths in the `[textures]`, `[fonts]`, and `[sounds]` sections using `name = path`. Blank lines and lines beginning with `#` are ignored; whitespace around names and values is trimmed. Names and values must be nonempty; `=` is allowed within values. Section and entry names are case-sensitive and must be unique within their scope.

`AssetManager` owns the texture, font, sound and button managers. Load a named entry through the appropriate method and access the corresponding manager to retrieve or remove it:

```cpp
AssetManager assets; // Or AssetManager assets("path/to/registry.txt");
assets.loadTexture("player");
sf::Texture& player = assets.getTextureManager().getTexture("player");
assets.loadFont("default");
sf::Font& font = assets.getFontManager().getFont("default");
```

The individual managers can also be used independently; their direct file and registry loaders remain available. Resources must outlive objects using them. Stop using resources before removing them, calling `assets.clear()`, or destroying the asset manager. Texture references can also be invalidated by loading or removing other textures. `SoundManager` stores `sf::SoundBuffer` objects; for playback, set the buffer on an `sf::Sound`.

Add each button in its own `[button:name]` section, for example:

```ini
[button:play]
position = 200, 100
size = 160, 50
text = Play
font = default
texture = pauseMenu
textSize = 20
textColor = 0, 0, 0, 255
shapeColor = 255, 255, 255, 255
showButtonShape = true
```

`position` and `size` are required; other properties are optional. `font` and `texture` are names in their respective registry sections, and nonempty text requires a font. Colors are comma-separated RGBA integers from 0 to 255. `showButtonShape` is `true` or `false`. Call `assets.loadButton("play")`, then `assets.getButtonManager().createButton("play", callback)`; callbacks are supplied in code. Likewise, call `assets.loadSound(name)` and use `assets.getSoundManager().getSound(name)` for a sound buffer.

Build `Debug-Test|Win32` and run `run-tests.cmd` to run the tests, or use `run-tests.cmd --asset-registry` or `run-tests.cmd --basic-menu-resize` for focused tests.

Test fixtures are in `Assets/TestAssets`; the default-registry integration check also verifies the game registry and its assets. Missing-file tests deliberately use nonexistent paths and check the resulting SFML diagnostics. The launcher and Visual Studio's `Debug-Test|Win32` debugger use OpenAL's null audio backend, so these runs do not test audible playback or depend on an audio device. When launching the test executable directly, set `ALSOFT_DRIVERS=null` in the environment before starting it.
