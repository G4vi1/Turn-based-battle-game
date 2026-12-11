# Turn Based Battle Game

🇺🇸 [English](README.md) | 🇧🇷 **Português (Brasil)**

## 🎮 [JOGUE AGORA PELO NAVEGADOR](https://g4vi1.github.io/Turn-based-battle-game/)

> Nenhuma instalação é necessária. Abra o link em um navegador moderno e jogue.

RPG de batalha por turnos escrito em **C++17** com **raylib**, incluindo uma fase de **Bullet Hell** em tempo real. O mesmo código pode ser compilado como aplicação desktop ou para navegadores com **Emscripten**, **WebAssembly** e **WebGL**.

O projeto começou como um estudo de orientação a objetos e evoluiu para explorar arquitetura de jogos, separação entre regras e interface, entrada por quadro, `deltaTime` e compilação multiplataforma.

## Estado atual

- Combate por turnos com habilidades, defesa e itens.
- HP, MP, inventário e validação de mana.
- Comportamento básico do inimigo.
- Fases Bullet Hell com diferentes padrões de projéteis.
- Progressão da alma: quadrado defensivo nos dois primeiros ataques e triângulo ofensivo a partir do terceiro.
- Tiros que destroem projéteis roxo-claro e são bloqueados por obstáculos roxo-escuros indestrutíveis.
- Dano e barras de vida atualizados durante o Bullet Hell.
- Efeitos sonoros para interface, combate, Bullet Hell e resultado da batalha.
- Controle completo por mouse ou teclado.
- Renderização, janela, entrada e temporização fornecidas pela raylib.
- Builds desktop Linux e WebAssembly.
- Página Web responsiva com tela cheia centralizada.
- Ambiente reproduzível com Nix Flakes.
- Build desktop isolado com Docker.

## Controles

| Ação | Teclas |
| --- | --- |
| Navegar pelos menus | `WASD` ou setas |
| Confirmar | `Z` |
| Voltar | `X` |
| Selecionar com o mouse | Movimento e clique esquerdo |
| Mover a alma no Bullet Hell | `WASD` ou setas, mantendo a tecla pressionada |
| Atirar após o despertar da alma | Manter `Z` pressionado |
| Fechar a janela desktop | `Esc` ou botão de fechar |

Na versão Web, clique uma vez sobre o jogo se o navegador ainda não estiver enviando o teclado para o canvas.

## Stack

| Tecnologia | Função |
| --- | --- |
| C++17 | Regras do jogo e aplicação |
| raylib 6.2 | Janela, desenho 2D, teclado, mouse e tempo |
| raylib audio | Carregamento e reprodução dos efeitos sonoros |
| CMake | Configuração dos builds e obtenção da raylib |
| FetchContent | Baixa a versão fixada da raylib |
| Ninja | Executa a compilação no ambiente Nix |
| Emscripten | Compila C++ para WebAssembly e integra o jogo ao navegador |
| WebAssembly | Executa o código compilado no navegador |
| WebGL | Backend gráfico usado pela raylib na Web |
| Nix Flakes | Fixa e fornece as ferramentas de desenvolvimento |
| Docker | Isola o build da versão desktop |

SDL3 e SDL_ttf não são mais dependências. A migração manteve as regras de batalha e os componentes principais da interface, trocando a camada de plataforma por raylib.

## Arquitetura

O projeto separa plataforma, interface e regras. Essa divisão permite que desktop e Web reutilizem o mesmo código.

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
    Characters --> Inventory[Inventory e Item]
    Characters --> PatternIds[Lista ordenada de PatternId]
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

### Loop da aplicação

`GameApplication` mantém vivos o renderer, os personagens, a batalha e a tela. Cada quadro:

1. Lê mouse e teclado da raylib e preenche `InputState`.
2. Entrega eventos de um único quadro para `BattleScreen::handleInput`.
3. Atualiza estados contínuos com `BattleScreen::update(deltaTime, input)`.
4. Consome a `AudioEventQueue` e reproduz os efeitos pelo `AudioManager`.
5. Desenha com `BattleScreen::draw`.

No desktop, um `while` chama essa sequência. Na Web, `emscripten_set_main_loop` entrega a função ao loop de animação do navegador. Assim, as duas plataformas compartilham as mesmas regras sem bloquear a página.

### Responsabilidades principais

- **`Renderer`** encapsula as chamadas de desenho da raylib.
- **`AudioManager`** encapsula o dispositivo e os `Sound` da raylib. **`AudioEventQueue`** desacopla os eventos produzidos por batalha, arena e interface da reprodução no fim de cada quadro.
- **`InputState`** separa eventos instantâneos, como confirmar, de estados contínuos, como manter uma direção pressionada.
- **`BattleScreen`** controla os estados `ACTIONS`, `SKILLS`, `ITEMS`, `ENEMY_TURN`, `BULLET_HELL` e `FINISHED`.
- **`Battle`** é a ponte entre o combate por turnos e o runtime do Bullet Hell: inicia a fase, aplica o dano acumulado ao herói e resolve seu término.
- **`Character`** guarda atributos, habilidades, inventário e uma lista ordenada de `PatternId`; não conhece as classes concretas dos ataques.
- **`AttackDirector`** percorre a sequência registrada do inimigo uma vez e, depois disso, escolhe aleatoriamente entre os mesmos ataques. `reset()` reinicia a progressão.
- **`PatternRegistry`** funciona como factory: converte um `PatternId` em um `std::unique_ptr<AttackPattern>` concreto.
- **`AttackPattern`** define o contrato de ciclo de vida (`start`, `update`, `isFinished` e `reset`) e os metadados do ataque. **`TimedAttackPattern`** reutiliza a lógica de duração, intervalo entre ondas, aviso e encerramento.
- **`PatternContext`** oferece a um padrão somente os serviços necessários: emissor, estado somente leitura da alma, dimensões da arena e gerador aleatório.
- **`BulletEmitter`** é a porta controlada para criar projéteis; os padrões não recebem nem administram diretamente o `std::vector<Bullet>`.
- **`Arena`** possui o padrão ativo, a `Soul`, projéteis inimigos, tiros da alma e alvos. Ela atualiza simulação, cadência de tiro, limites, colisões, invencibilidade temporária, remoção de entidades e dano acumulado.
- **`Soul`** trata movimento, invencibilidade, direção e o modo atual. Nos dois primeiros padrões ela é quadrada e apenas desvia; a partir do terceiro assume o modo triangular ofensivo, pode mirar com `Espaço` + WASD/setas e atirar com `Z`.
- **`SoulProjectile`** representa os tiros do jogador e destrói os projéteis roxo-claro dos padrões. Ao colidir com um **`Target`** roxo-escuro, o tiro para e o obstáculo permanece; esses obstáculos são indestrutíveis e precisam ser desviados. **`Bullet`** continua responsável pelos projéteis inimigos.
- **`web/shell.html`** define o canvas responsivo, carregamento e modo tela cheia da versão Web.

### Progressão e colisões da alma

Nos dois primeiros padrões, a alma é um quadrado e só pode se mover. Ao concluir o segundo padrão, ela desperta como um triângulo para o terceiro ataque, pode mirar com `Espaço` + WASD/setas e passa a disparar mantendo `Z` pressionado.

No modo ofensivo, os projéteis roxo-claro dos ataques existentes podem ser destruídos. Os quadrados roxo-escuros adicionais não recebem dano: eles absorvem o tiro, emitem um efeito de bloqueio e continuam atravessando a arena. A cadência, as colisões e a remoção dos tiros são controladas pela `Arena`, independentemente da taxa de quadros.

### Áudio orientado a eventos

`BattleScreen`, `Battle` e `Arena` emitem valores de `AudioEvent` sem chamar a raylib diretamente. No fim do quadro, `GameApplication` consome a `AudioEventQueue`; então o `AudioManager` aplica volume e intervalo mínimo e chama `PlaySound`. O disparo só produz som quando o cooldown realmente permite criar o projétil, e as colisões distinguem destruição de projétil e bloqueio pelo obstáculo escuro.

Há efeitos para navegação, confirmação, cancelamento, tiro, projétil destruído, tiro bloqueado, dano, despertar da alma, habilidade, cura, item, defesa, início do Bullet Hell, vitória, game over e restart. O movimento da alma não produz som. Os efeitos vêm dos pacotes CC0 **Kenney Interface Sounds** e **Kenney Sci-Fi Sounds**; origem, arquivos usados e licenças ficam em `resources/audio/LICENSES.md`.

No build Web, `resources/` é pré-carregado pelo Emscripten e gera `game.data`. O navegador pode exigir o primeiro clique no canvas antes de liberar o contexto de áudio.

### Fluxo de uma fase Bullet Hell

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
    loop a cada quadro
        UI->>B: movimento + updateBulletHell(deltaTime)
        B->>A: update(deltaTime)
        A->>P: update(context, deltaTime)
        P->>A: projéteis via BulletEmitter
        A-->>B: dano acumulado
        B->>B: aplica somente o dano novo ao herói
    end
    UI->>B: resolveBulletHell()
```

Cada padrão declara `PatternMetadata` com identificador, nome, dificuldade, duração, dimensões próprias da arena e, opcionalmente, tempo de aviso. O `TimedAttackPattern` pausa a geração durante o aviso, chama `spawnWave()` no intervalo configurado e encerra no limite de duração. Ao terminar, a `Arena` remove inclusive projéteis perseguidores que ainda estejam visíveis, evitando fases sem fim.

Os dez ataques atuais ficam em `include/BulletHell/Patterns/` e `src/BulletHell/Patterns/`. A ordem registrada para o Leviathan vai de `ShadowRain` (dificuldade 1) até `DreadMaze` (dificuldade 10); após executar essa sequência, o diretor passa a selecionar aleatoriamente entre eles.

### Como adicionar um padrão

1. Crie uma classe em `BulletHell/Patterns` derivada de `TimedAttackPattern` e implemente `spawnWave(PatternContext&)`. Sobrescreva `resetPatternState()` se o padrão guardar estado próprio.
2. Adicione o novo valor ao enum `PatternId` e registre sua construção em `PatternRegistry::create`.
3. Inclua o arquivo-fonte no target `game` do `CMakeLists.txt`.
4. Adicione o `PatternId` ao personagem em `GameData/Characters.cpp`, na posição desejada da progressão.

Essa separação mantém seleção, construção, temporização, emissão e simulação independentes. Um padrão novo descreve apenas o formato das ondas, sem duplicar colisão, dano, movimento da alma ou integração com a UI.

## Estrutura

```text
.
├── .github/workflows/
│   └── deploy-web.yml         # Compila e publica o jogo após cada push na main
├── CMakeLists.txt              # Targets desktop e Web
├── Dockerfile                 # Build desktop isolado
├── flake.nix                  # Ambiente de desenvolvimento
├── flake.lock                 # Versões exatas do ambiente
├── include/
│   ├── Actions/               # Interface Action e ações concretas
│   ├── Audio/                 # Eventos, fila e gerenciador de efeitos sonoros
│   ├── BulletHell/            # Runtime, seleção, factory, contexto e contratos
│   │   └── Patterns/          # Declarações dos ataques concretos
│   ├── GameData/              # Personagens e conteúdo inicial
│   └── UI/                    # Renderer, tela, botões, barras e entrada
├── src/
│   ├── Audio/                 # Reprodução e consumo dos eventos de áudio
│   └── BulletHell/
│       └── Patterns/          # Implementações das ondas de cada ataque
├── scripts/
│   ├── build-web.sh           # Gera HTML, JavaScript e WebAssembly
│   └── serve-web.sh           # Servidor local na porta 8000
├── web/shell.html             # Página personalizada da versão Web
├── resources/audio/           # Efeitos CC0 e registro das licenças
└── docs/                      # Histórico e relatório da migração
```

## Dependências

O caminho recomendado é o Nix, pois o `flake.lock` fixa CMake, Ninja, GCC, Emscripten, Python e `pkg-config`.

### Nix, recomendado

Após instalar o Nix e habilitar Flakes, execute na raiz:

```bash
nix develop
```

Esse ambiente fornece CMake, Ninja, GCC, Emscripten, Python 3 e `pkg-config`. A raylib não precisa ser instalada globalmente: o CMake baixa a versão **6.2** declarada em `FetchContent`.

### Instalação manual no Ubuntu/Debian

Para o desktop:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build pkg-config \
    libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev \
    libxcursor-dev libxi-dev
```

Para a Web, também é necessário instalar e ativar o SDK do Emscripten. O Nix evita essa configuração manual.

## Executar no desktop

O comando recomendado entra no ambiente Nix, configura, compila e abre o jogo
automaticamente:

```bash
./scripts/run-desktop.sh
```

Para apenas compilar, sem abrir o jogo:

```bash
./scripts/run-desktop.sh --build-only
```

## Executar no navegador

Compile dentro do ambiente Nix:

```bash
nix develop
./scripts/build-web.sh
```

São gerados:

```text
build-web/game.html
build-web/game.js
build-web/game.wasm
```

Inicie o servidor:

```bash
./scripts/serve-web.sh
```

Abra [http://localhost:8000/game.html](http://localhost:8000/game.html). Para encerrar, pressione `Ctrl+C` no terminal do servidor.

Não abra `game.html` diretamente com `file://`: navegadores normalmente bloqueiam o WebAssembly nesse modo.

## Executar a versão publicada com GitHub Pages

A versão pública está disponível em:

### [https://g4vi1.github.io/Turn-based-battle-game/](https://g4vi1.github.io/Turn-based-battle-game/)

A publicação é automática e segue este fluxo simples:

```text
push na main → GitHub Actions compila o WebAssembly → GitHub Pages publica
```

O processo está definido em `.github/workflows/deploy-web.yml`. Cada push bem-sucedido na `main` substitui a versão pública anterior, sem upload manual.

### Como o build Web funciona

1. `emcmake` configura o CMake com o toolchain do Emscripten.
2. O CMake seleciona `PLATFORM=Web` para a raylib.
3. O C++ vira `game.wasm`; a integração fica em `game.js`.
4. A raylib desenha no canvas por WebGL.
5. O Emscripten injeta o programa em `web/shell.html` e gera `game.html`.

`ASYNCIFY` mantém compatibilidade com chamadas de espera usadas pela plataforma, e `ALLOW_MEMORY_GROWTH` permite que a memória WebAssembly cresça quando necessário.

## Docker

O Dockerfile compila a versão **desktop** em Ubuntu. Ele instala compilador, CMake, Ninja e as bibliotecas exigidas pelo backend Linux da raylib. SDL3 não é instalado.

Crie a imagem:

```bash
docker build -t turn-based-battle-game .
```

Em um host Linux com X11, execute compartilhando o display:

```bash
docker run --rm -it \
    -e DISPLAY="$DISPLAY" \
    -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
    turn-based-battle-game
```

O servidor X do host precisa permitir a conexão local do container. Isso varia entre distribuições e ambientes Wayland. Para desenvolvimento diário e build Web, prefira Nix; o Docker serve para validar o desktop em um ambiente limpo.

## Migração de SDL3 para raylib

| Antes | Agora |
| --- | --- |
| `SDL_Window` e `SDL_Renderer` | `InitWindow`, `BeginDrawing` e `EndDrawing` |
| Fila de eventos SDL | Consulta de estado por quadro da raylib |
| `SDL_FRect` e desenho SDL | `Rectangle` e funções `Draw*` |
| SDL_ttf, surfaces e textures | Fonte padrão e `DrawTextEx` |
| Temporização SDL | `GetFrameTime()` |

`Renderer`, `BattleScreen`, `Button` e `HealthBar` conservaram suas responsabilidades. `UiColor` e `InputState` evitam que detalhes da raylib se espalhem pelas regras.

Veja [o relatório de migração](docs/relatorio-migracao-raylib.md) e [o registro da versão SDL3](docs/baseline-sdl3.md).

## Solução de problemas

### `nix: command not found`

Após instalar o Nix, abra um novo terminal. Sessões já abertas não recebem automaticamente as variáveis do Nix.

### `Manually specified source directory is missing`

Um build antigo guardou `FETCHCONTENT_SOURCE_DIR_RAYLIB`. Gere um diretório de build novo ou remova apenas o cache antigo e configure novamente.

### A porta 8000 já está em uso

Outro servidor pode continuar aberto. Encerre-o com `Ctrl+C` ou use outra porta:

```bash
python3 -m http.server 8001 --directory build-web
```

### O teclado não responde na Web

Clique dentro do jogo para dar foco ao canvas.

## Próximos passos

- Adicionar música de batalha com volume separado dos efeitos.
- Carregar uma fonte própria.
- Criar sprites e animações.
- Adaptar o layout interno a diferentes proporções de tela.
- Testar regras de batalha independentemente da renderização.

## Licença

Consulte [LICENSE](LICENSE).
