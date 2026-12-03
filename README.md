# Turn Based Battle Game

🇺🇸 **English** | 🇧🇷 [Português (Brasil)](README.pt-BR.md)

## 🎮 [PLAY THE GAME ONLINE](https://g4vi1.github.io/Turn-based-battle-game/)

> No installation required. Open the link in a modern browser and play.

A turn-based RPG written in **C++17** with **raylib**, including real-time **Bullet Hell** phases. The same game code can be built as a desktop application or for browsers with **Emscripten**, **WebAssembly**, and **WebGL**.

The project started as an object-oriented programming exercise and evolved into a study of game architecture, separation between rules and presentation, frame-based input, `deltaTime`, and cross-platform compilation.

## Current features

- Turn-based combat with skills, defense, and items.
- HP, MP, inventory, and mana validation.
- Basic enemy behavior.
- Bullet Hell phases with several projectile patterns.
- Live damage and health-bar updates during Bullet Hell.
- Full mouse and keyboard controls.
- Windowing, rendering, input, and timing through raylib.
- Linux desktop and WebAssembly builds.
- Responsive Web page with centered fullscreen mode.
- Reproducible development environment with Nix Flakes.
- Isolated desktop build with Docker.

## Controls

| Action | Input |
| --- | --- |
| Navigate menus | `WASD` or arrow keys |
| Confirm | `Z` |
| Go back | `X` |
| Select with the mouse | Move and left-click |
| Move the soul during Bullet Hell | Hold `WASD` or the arrow keys |
| Close the desktop window | `Esc` or the window close button |

In the Web version, click the game once if the browser is not sending keyboard input to the canvas yet.

## Technology stack

| Technology | Role |
| --- | --- |
| C++17 | Game rules and application code |
| raylib 6.2 | Windowing, 2D rendering, keyboard, mouse, and timing |
| CMake | Build configuration and raylib dependency setup |
| FetchContent | Downloads the pinned raylib release |
| Ninja | Runs compilation inside the Nix environment |
| Emscripten | Compiles C++ to WebAssembly and connects it to the browser |
| WebAssembly | Runs the compiled game code in the browser |
| WebGL | Graphics backend used by raylib on the Web |
| Nix Flakes | Pins and provides development tools |
| Docker | Isolates the desktop build environment |

SDL3 and SDL_ttf are no longer project dependencies. The migration preserved the battle rules and the main UI components while replacing the platform layer with raylib.

## Architecture

The project separates platform integration, user interface, and battle rules. This allows the desktop and Web builds to share the same game code.

```mermaid
flowchart TD
    Main[main.cpp] --> App[GameApplication]
    App --> Input[InputState]
    App --> Screen[BattleScreen]
    App --> Renderer[Renderer]
    Screen --> Battle[Battle]
    Battle --> Characters[Character]
    Characters --> Skills[Skill]
    Characters --> Inventory[Inventory and Item]
    Battle --> Arena[Bullet Hell Arena]
    Arena --> Pattern[BulletPattern]
    Arena --> Bullets[Bullet]
    Arena --> Soul[Soul]
    Renderer --> Raylib[raylib]
    Input --> Raylib
    Raylib --> Desktop[Desktop / OpenGL]
    Raylib --> Web[Canvas / WebGL / WebAssembly]
```

### Application loop

`GameApplication` keeps the renderer, characters, battle, and battle screen alive. Every frame:

1. Reads mouse and keyboard state from raylib and fills `InputState`.
2. Sends single-frame events to `BattleScreen::handleInput`.
3. Updates continuous states through `BattleScreen::update(deltaTime, input)`.
4. Draws the frame through `BattleScreen::draw`.

On desktop, a `while` loop runs this sequence. On the Web, `emscripten_set_main_loop` hands the frame function to the browser animation loop. Both platforms therefore share the same rules without blocking the page.

### Main responsibilities

- **`Renderer`** wraps raylib drawing calls.
- **`InputState`** separates instant events, such as confirming, from continuous states, such as holding a direction.
- **`BattleScreen`** manages the `ACTIONS`, `SKILLS`, `ITEMS`, `ENEMY_TURN`, `BULLET_HELL`, and `FINISHED` states.
- **`Battle`** validates and executes skills, items, defense, enemy turns, and Bullet Hell phases.
- **`Character`** stores attributes, skills, attack patterns, and inventory.
- **`Arena`, `Soul`, `BulletPattern`, and `Bullet`** implement movement, projectiles, collisions, temporary invincibility, and real-time damage.
- **`web/shell.html`** defines the responsive canvas, loading state, and fullscreen presentation.

## Project structure

```text
.
├── .github/workflows/
│   └── deploy-web.yml         # Builds and publishes the game on every main push
├── CMakeLists.txt              # Desktop and Web targets
├── Dockerfile                 # Isolated desktop build
├── flake.nix                  # Development environment
├── flake.lock                 # Exact environment versions
├── include/
│   ├── Actions/               # Action interface and concrete actions
│   ├── BulletHell/            # Arena, soul, projectiles, and patterns
│   ├── GameData/              # Characters and initial game content
│   └── UI/                    # Renderer, screen, buttons, bars, and input
├── src/                       # C++ implementations
├── scripts/
│   ├── build-web.sh           # Generates HTML, JavaScript, and WebAssembly
│   └── serve-web.sh           # Local server on port 8000
├── web/shell.html             # Custom Web page
└── docs/                      # Migration report and historical notes
```

## Dependencies

Nix is the recommended setup because `flake.lock` pins CMake, Ninja, GCC, Emscripten, Python, and `pkg-config`.

### Nix — recommended

After installing Nix and enabling Flakes, run this from the repository root:

```bash
nix develop
```

The environment provides CMake, Ninja, GCC, Emscripten, Python 3, and `pkg-config`. You do not need to install raylib globally: CMake downloads version **6.2** through `FetchContent`.

### Manual setup on Ubuntu/Debian

For the desktop build:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build pkg-config \
    libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev \
    libxcursor-dev libxi-dev
```

The Web build also requires an installed and activated Emscripten SDK. Nix avoids this manual configuration.

## Run the desktop build

Inside `nix develop`:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/game
```

Without Ninja, omit `-G Ninja` and use the default generator available on your system:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/game
```

## Run in a browser

Build the Web version inside the Nix environment:

```bash
nix develop
./scripts/build-web.sh
```

This generates:

```text
build-web/game.html
build-web/game.js
build-web/game.wasm
```

Start the local server:

```bash
./scripts/serve-web.sh
```

Open [http://localhost:8000/game.html](http://localhost:8000/game.html). To stop the server, press `Ctrl+C` in its terminal.

Do not open `game.html` directly through `file://`: browsers commonly block WebAssembly loading in that context.

## Run the published version with GitHub Pages

The public version is available at:

### [https://g4vi1.github.io/Turn-based-battle-game/](https://g4vi1.github.io/Turn-based-battle-game/)

The deployment is automatic and follows this short flow:

```text
push to main → GitHub Actions builds WebAssembly → GitHub Pages publishes it
```

The workflow is defined in `.github/workflows/deploy-web.yml`. A successful push to `main` replaces the previous public version; no manual upload is required.

### How the Web build works

1. `emcmake` configures CMake with the Emscripten toolchain.
2. CMake selects `PLATFORM=Web` for raylib.
3. The C++ code becomes `game.wasm`, with browser integration in `game.js`.
4. raylib renders to the canvas through WebGL.
5. Emscripten injects the program into `web/shell.html` and produces `game.html`.

`ASYNCIFY` preserves compatibility with platform wait calls, while `ALLOW_MEMORY_GROWTH` lets WebAssembly memory grow when required.

## Docker

The Dockerfile builds the **desktop** version on Ubuntu. It installs the compiler, CMake, Ninja, and the Linux development libraries required by the raylib backend. SDL3 is not installed.

Build the image:

```bash
docker build -t turn-based-battle-game .
```

On a Linux host using X11, run it by sharing the display:

```bash
docker run --rm -it \
    -e DISPLAY="$DISPLAY" \
    -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
    turn-based-battle-game
```

The host X server must allow the local container connection. The exact configuration varies across distributions and Wayland environments. Prefer Nix for daily development and Web builds; Docker is useful for validating the desktop build in a clean environment.

## SDL3 to raylib migration

| Before | Now |
| --- | --- |
| `SDL_Window` and `SDL_Renderer` | `InitWindow`, `BeginDrawing`, and `EndDrawing` |
| SDL event queue | Per-frame raylib state queries |
| `SDL_FRect` and SDL drawing | `Rectangle` and `Draw*` functions |
| SDL_ttf, surfaces, and textures | Default font and `DrawTextEx` |
| SDL timing | `GetFrameTime()` |

`Renderer`, `BattleScreen`, `Button`, and `HealthBar` kept their responsibilities. `UiColor` and `InputState` prevent raylib details from spreading into the game rules.

See the [migration report](docs/relatorio-migracao-raylib.md) and the [SDL3 baseline](docs/baseline-sdl3.md).

## Troubleshooting

### `nix: command not found`

Open a new terminal after installing Nix. Existing shell sessions do not automatically receive the Nix environment variables.

### `Manually specified source directory is missing`

An older build cached `FETCHCONTENT_SOURCE_DIR_RAYLIB`. Configure a fresh build directory or remove only the old cache and configure again.

### Port 8000 is already in use

Another server may still be running. Stop it with `Ctrl+C`, or use another port:

```bash
python3 -m http.server 8001 --directory build-web
```

### Keyboard input does not work on the Web

Click inside the game to give the canvas focus.

## Possible next steps

- Add sound effects and music.
- Load a custom font.
- Create character sprites and animations.
- Adapt the internal layout to different aspect ratios.
- Test battle rules independently from rendering.

## License

See [LICENSE](LICENSE).
