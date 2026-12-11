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
- Soul progression: a defensive square for the first two attacks and an offensive triangle from the third attack onward.
- Shots that destroy light-purple projectiles and are blocked by indestructible dark-purple obstacles.
- Live damage and health-bar updates during Bullet Hell.
- Sound effects for the interface, combat, Bullet Hell, and battle results.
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
| Shoot after the Soul awakens | Hold `Z` |
| Close the desktop window | `Esc` or the window close button |

In the Web version, click the game once if the browser is not sending keyboard input to the canvas yet.

## Technology stack

| Technology | Role |
| --- | --- |
| C++17 | Game rules and application code |
| raylib 6.2 | Windowing, 2D rendering, keyboard, mouse, and timing |
| raylib audio | Sound-effect loading and playback |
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
    App --> Audio[AudioManager]
    Screen --> AudioEvents[AudioEventQueue]
    Battle --> AudioEvents
    Arena --> AudioEvents
    AudioEvents --> Audio
    Screen --> Battle[Battle]
    Battle --> Characters[Character]
    Characters --> Skills[Skill]
    Characters --> Inventory[Inventory and Item]
    Characters --> PatternIds[Ordered PatternId list]
    Battle --> Director[AttackDirector]
    Director --> Registry[PatternRegistry]
    Registry --> Pattern[AttackPattern]
    Battle --> Arena[Arena]
    Arena --> Context[PatternContext]
    Context --> Pattern
    Context --> Emitter[BulletEmitter]
    Emitter --> Bullets[Bullet]
    Arena --> Soul[Soul]
    Renderer --> Raylib[raylib]
    Audio --> Raylib
    Input --> Raylib
    Raylib --> Desktop[Desktop / OpenGL]
    Raylib --> Web[Canvas / WebGL / WebAssembly]
```

### Application loop

`GameApplication` keeps the renderer, characters, battle, and battle screen alive. Every frame:

1. Reads mouse and keyboard state from raylib and fills `InputState`.
2. Sends single-frame events to `BattleScreen::handleInput`.
3. Updates continuous states through `BattleScreen::update(deltaTime, input)`.
4. Consumes `AudioEventQueue` and plays effects through `AudioManager`.
5. Draws the frame through `BattleScreen::draw`.

On desktop, a `while` loop runs this sequence. On the Web, `emscripten_set_main_loop` hands the frame function to the browser animation loop. Both platforms therefore share the same rules without blocking the page.

### Main responsibilities

- **`Renderer`** wraps raylib drawing calls.
- **`AudioManager`** wraps raylib's audio device and `Sound` objects. **`AudioEventQueue`** decouples events produced by the battle, arena, and UI from playback at the end of each frame.
- **`InputState`** separates instant events, such as confirming, from continuous states, such as holding a direction.
- **`BattleScreen`** manages the `ACTIONS`, `SKILLS`, `ITEMS`, `ENEMY_TURN`, `BULLET_HELL`, and `FINISHED` states.
- **`Battle`** bridges turn-based combat and the Bullet Hell runtime: it starts the phase, applies newly accumulated damage to the hero, and resolves its end.
- **`Character`** stores attributes, skills, inventory, and an ordered list of `PatternId` values; it does not know the concrete attack classes.
- **`AttackDirector`** runs through the enemy's registered sequence once, then randomly selects among the same attacks. `reset()` restarts the progression.
- **`PatternRegistry`** is a factory that converts a `PatternId` into a concrete `std::unique_ptr<AttackPattern>`.
- **`AttackPattern`** defines the lifecycle (`start`, `update`, `isFinished`, and `reset`) and attack metadata. **`TimedAttackPattern`** shares duration, wave interval, warning, and completion logic.
- **`PatternContext`** exposes only the services a pattern needs: the emitter, read-only Soul state, arena dimensions, and random generator.
- **`BulletEmitter`** is the controlled projectile creation interface; patterns never own or directly manipulate the `std::vector<Bullet>`.
- **`Arena`** owns the active pattern, `Soul`, enemy projectiles, Soul shots, and targets. It updates simulation, firing cadence, bounds, collisions, temporary invincibility, entity removal, and accumulated damage.
- **`Soul`** handles movement, invincibility, and its current mode. It is a dodge-only square for the first two patterns, then becomes an offensive triangle that can shoot from the third attack onward.
- **`SoulProjectile`** represents player shots and destroys the patterns' light-purple projectiles. When a shot collides with a dark-purple **`Target`**, the shot stops and the obstacle remains; these obstacles are indestructible and must be dodged. **`Bullet`** remains responsible for enemy projectiles.
- **`web/shell.html`** defines the responsive canvas, loading state, and fullscreen presentation.

### Soul progression and collisions

During the first two patterns, the Soul is a movement-only square. After completing the second pattern, it awakens as a triangle for the third attack and can shoot by holding `Z`. Hold `Space` with WASD or an arrow key to turn it and choose the firing direction.

In offensive mode, the existing attacks' light-purple projectiles can be destroyed. The additional dark-purple squares cannot be damaged: they absorb the shot, play a blocked-shot effect, and continue through the arena. Firing cadence, collisions, and shot removal are controlled by `Arena` independently of frame rate.

### Event-driven audio

`BattleScreen`, `Battle`, and `Arena` emit `AudioEvent` values without calling raylib directly. At the end of each frame, `GameApplication` consumes `AudioEventQueue`; `AudioManager` then applies volume and minimum intervals and calls `PlaySound`. A shot produces sound only when its cooldown actually allows the projectile to be created, and collisions distinguish projectile destruction from a shot blocked by a dark obstacle.

Effects cover navigation, confirmation, cancellation, shooting, projectile destruction, blocked shots, damage, Soul awakening, skills, healing, items, defense, Bullet Hell start, victory, game over, and restart. Soul movement is silent. Effects come from the CC0 **Kenney Interface Sounds** and **Kenney Sci-Fi Sounds** packs; provenance, selected files, and licenses are recorded in `resources/audio/LICENSES.md`.

For Web builds, Emscripten preloads `resources/` into `game.data`. The browser may require the first click on the canvas before enabling its audio context.

### Bullet Hell phase flow

```mermaid
sequenceDiagram
    participant UI as BattleScreen
    participant B as Battle
    participant D as AttackDirector
    participant R as PatternRegistry
    participant A as Arena
    participant P as AttackPattern

    UI->>B: startEnemyBulletHell()
    B->>D: next()
    D-->>B: PatternId
    B->>R: create(PatternId)
    R-->>B: unique_ptr<AttackPattern>
    B->>A: startPattern(pattern)
    A->>P: start(PatternContext)
    loop every frame
        UI->>B: movement + updateBulletHell(deltaTime)
        B->>A: update(deltaTime)
        A->>P: update(context, deltaTime)
        P->>A: projectiles through BulletEmitter
        A-->>B: accumulated damage
        B->>B: apply only new damage to the hero
    end
    UI->>B: resolveBulletHell()
```

Each pattern declares `PatternMetadata` containing its identifier, name, difficulty, duration, arena dimensions, and an optional warning duration. `TimedAttackPattern` pauses spawning during the warning, calls `spawnWave()` at the configured interval, and finishes at the duration limit. When it finishes, `Arena` also removes any homing bullets still on screen, preventing an endless phase.

The ten current attacks live under `include/BulletHell/Patterns/` and `src/BulletHell/Patterns/`. Leviathan's registered order progresses from `ShadowRain` (difficulty 1) to `DreadMaze` (difficulty 10); after that scripted sequence, the director selects randomly among them.

### Adding an attack pattern

1. Create a class under `BulletHell/Patterns` derived from `TimedAttackPattern` and implement `spawnWave(PatternContext&)`. Override `resetPatternState()` when the pattern keeps custom state.
2. Add its value to the `PatternId` enum and register its construction in `PatternRegistry::create`.
3. Add the source file to the `game` target in `CMakeLists.txt`.
4. Add the `PatternId` to the character in `GameData/Characters.cpp` at the desired position in the progression.

This separation keeps selection, construction, timing, emission, and simulation independent. A new pattern describes only its wave shape without duplicating collision, damage, Soul movement, or UI integration.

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
│   ├── Audio/                 # Events, queue, and sound-effect manager
│   ├── BulletHell/            # Runtime, selection, factory, context, and contracts
│   │   └── Patterns/          # Concrete attack declarations
│   ├── GameData/              # Characters and initial game content
│   └── UI/                    # Renderer, screen, buttons, bars, and input
├── src/
│   ├── Audio/                 # Audio-event consumption and playback
│   └── BulletHell/
│       └── Patterns/          # Wave implementations for each attack
├── scripts/
│   ├── build-web.sh           # Generates HTML, JavaScript, and WebAssembly
│   └── serve-web.sh           # Local server on port 8000
├── web/shell.html             # Custom Web page
├── resources/audio/           # CC0 effects and license records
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

The recommended command handles the Nix environment, configuration, build, and
launch automatically:

```bash
./scripts/run-desktop.sh
```

To compile without opening the game:

```bash
./scripts/run-desktop.sh --build-only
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

- Add battle music with volume control separate from sound effects.
- Load a custom font.
- Create character sprites and animations.
- Adapt the internal layout to different aspect ratios.
- Test battle rules independently from rendering.

## License

See [LICENSE](LICENSE).
