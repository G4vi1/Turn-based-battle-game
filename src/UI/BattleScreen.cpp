#include "UI/BattleScreen.hpp"
#include "Audio/AudioEventQueue.hpp"
#include <chrono>
#include <iostream>
#include <string>

using namespace std;

/*
    BattleScreen connects battle rules to the visual interface.

    It draws the current screen, translates InputState into player actions,
    changes between interface states, and displays temporary battle effects.
    Battle calculations remain inside Battle and Character.
*/

namespace
{
// Layout and timing values used only by this source file.
constexpr float WINDOW_WIDTH = 1280.0f;
constexpr float WINDOW_HEIGHT = 720.0f;
constexpr float PANEL_X = 40.0f;
constexpr float PANEL_WIDTH = 1200.0f;
constexpr float ENEMY_PANEL_Y = 40.0f;
constexpr float HERO_PANEL_Y = 540.0f;
constexpr float PANEL_HEIGHT = 140.0f;
constexpr float ACTION_BUTTON_Y = 582.0f;
constexpr float SKILL_BUTTON_Y = 550.0f;
constexpr float SKILL_BUTTON_HEIGHT = 50.0f;
constexpr std::uint64_t EFFECT_DURATION_MS = 700;
constexpr std::uint64_t GAME_OVER_DURATION_MS = 1500;
constexpr float BULLET_HELL_X = 440.0f;
constexpr float BULLET_HELL_Y = 245.0f;
constexpr float DEFAULT_BULLET_HELL_WIDTH = 400.0f;
constexpr float DEFAULT_BULLET_HELL_HEIGHT = 250.0f;

std::uint64_t currentTimeMilliseconds()
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now).count();
}
}

// Stores references to the active battle and creates the fixed UI controls.

BattleScreen::BattleScreen(
    Renderer& renderer,
    Battle& battle,
    AudioEventQueue* audioEvents
)
    : renderer(renderer),
      battle(battle),
      hero(battle.getHero()),
      enemy(battle.getEnemy()),
      audioEvents(audioEvents),


      // Main actions

      skillButton(580, ACTION_BUTTON_Y, 180, 55, "SKILL"),
      itemButton(790, ACTION_BUTTON_Y, 180, 55, "ITEM"),
      defendButton(1000, ACTION_BUTTON_Y, 180, 55, "DEFEND"),

      backButton(380, 555, 120, 45, "BACK"),
      continueButton(880, ACTION_BUTTON_Y, 200, 55, "CONTINUE"),
      restartButton(780, ACTION_BUTTON_Y, 180, 55, "RESTART"),
      exitButton(1000, ACTION_BUTTON_Y, 180, 55, "EXIT"),

      heroHealthBar(70, 612, 250, 15, hero.getMaxHealth(), {40, 180, 70, 255}),
      heroManaBar(70, 662, 250, 15, hero.getMaxMana(), {150, 50, 200, 255}),

      enemyHealthBar(70, 112, 250, 15, enemy.getMaxHealth(), {40, 180, 70, 255}),
      enemyManaBar(70, 162, 250, 15, enemy.getMaxMana(), {150, 50, 200, 255})
{
    addBattleLog("Battle started. Archangel's turn.");
    updateSkillButtons();
    updateItemButtons();
}

// Draws one complete frame according to the current screen state.
void BattleScreen::draw(){
    renderer.clear();

    drawBackground();

    heroHealthBar.setHealth(hero.getHealth());
    heroManaBar.setHealth(hero.getMana());

    enemyHealthBar.setHealth(enemy.getHealth());
    enemyManaBar.setHealth(enemy.getMana());

    // Enemy status at the top center
    drawEnemyPanel();

    if (state == BattleScreenState::ACTIONS)
    {
        drawHeroPanel();
        drawActionSlots();
    }
    else if (state == BattleScreenState::SKILLS){
        drawBottom();
    }
    else if (state == BattleScreenState::ITEMS){
        drawBottom();
    }
    else if (state == BattleScreenState::BULLET_HELL)
    {
        drawHeroPanel();
        drawBulletHell();
    }
    else
    {
        drawHeroPanel();

        if (state == BattleScreenState::ENEMY_TURN)
        {
            continueButton.draw(renderer);
        }
        else if (state == BattleScreenState::FINISHED)
        {
            restartButton.draw(renderer);
            exitButton.draw(renderer);
        }
    }

    drawTurnIndicator();
    drawBattleLog();
    drawBattleEffect();

    if (state == BattleScreenState::FINISHED && exitPointerHovered)
    {
        renderer.setDrawColor(20, 20, 24, 255);
        renderer.drawFilledRect(932, 526, 248, 48);
        renderer.setDrawColor(210, 210, 210, 255);
        renderer.drawRect(932, 526, 248, 48);
#ifdef __EMSCRIPTEN__
        renderer.drawText("Choosing Exit will close the game.", 943, 542, 14);
#else
        renderer.drawText("Choosing Exit will close this window.", 943, 542, 14);
#endif
    }

    renderer.present();
}

void BattleScreen::update(float deltaTime, const InputState& input)
{
    if (state == BattleScreenState::GAME_OVER && currentTimeMilliseconds() >= effectEndsAt)
    {
        state = BattleScreenState::FINISHED;
        menuSelection = 0;
    }

    // Real-time movement is only processed during the Bullet Hell phase.
    if (state != BattleScreenState::BULLET_HELL)
    {
        return;
    }

    if (input.aimModifier)
    {
        // Space turns movement keys into aiming keys. Opposing inputs cancel
        // each other; vertical input wins when a diagonal is held.
        if (input.moveUp != input.moveDown)
        {
            battle.aimBulletHellSoul(input.moveUp ? SoulDirection::Up
                                                  : SoulDirection::Down);
        }
        else if (input.moveLeft != input.moveRight)
        {
            battle.aimBulletHellSoul(input.moveLeft ? SoulDirection::Left
                                                    : SoulDirection::Right);
        }
    }
    else if (input.moveUp)
    {
        battle.moveBulletHellSoulUp(deltaTime);
    }

    if (!input.aimModifier && input.moveDown)
    {
        battle.moveBulletHellSoulDown(deltaTime);
    }

    if (!input.aimModifier && input.moveLeft)
    {
        battle.moveBulletHellSoulLeft(deltaTime);
    }

    if (!input.aimModifier && input.moveRight)
    {
        battle.moveBulletHellSoulRight(deltaTime);
    }

    if (input.shoot)
    {
        battle.shootBulletHellSoul();
    }

    const double healthBeforeUpdate = hero.getHealth();
    battle.updateBulletHell(deltaTime);

    if (hero.getHealth() < healthBeforeUpdate)
    {
        startEffect(static_cast<int>(VisualEffect::HERO_HIT));
    }

    if (!battle.isBulletHellReadyToResolve())
    {
        return;
    }

    battle.resolveBulletHell(battleMessage);
    addBattleLog(battleMessage);

    if (!hero.isAlive())
    {
        state = BattleScreenState::GAME_OVER;
        startEffect(static_cast<int>(VisualEffect::GAME_OVER));
        addBattleLog("Defeat!");
        emitAudio(AudioEvent::GameOver);
    }
    else
    {
        state = BattleScreenState::ACTIONS;
    }
}

// Draws the background of the battle screen.

void BattleScreen::drawBackground()
{
    renderer.setDrawColor(
        20,
        20,
        20,
        255
    );

    renderer.drawFilledRect(
        0,
        0,
        WINDOW_WIDTH,
        WINDOW_HEIGHT
    );
}

// Draws the hero panel.

void BattleScreen::drawHeroPanel()
{
    renderer.setDrawColor(
        60,
        60,
        60,
        255
    );

    renderer.drawFilledRect(
        PANEL_X,
        HERO_PANEL_Y,
        PANEL_WIDTH,
        PANEL_HEIGHT
    );

    // Name

    renderer.drawText(
        hero.getName().c_str(),
        70,
        552,
        26
    );

    // Health text

    std::string healthText =
        std::to_string(static_cast<int>(hero.getHealth())) +
        " / " +
        std::to_string(static_cast<int>(hero.getMaxHealth()));

    renderer.drawText(
        ("HP " + healthText).c_str(),
        70,
        585,
        18
    );

    heroHealthBar.draw(renderer);

    // Mana text

    std::string manaText =
        std::to_string(static_cast<int>(hero.getMana())) +
        " / " +
        std::to_string(static_cast<int>(hero.getMaxMana()));

    renderer.drawText(
        ("MP " + manaText).c_str(),
        70,
        635,
        18
    );

    heroManaBar.draw(renderer);

    if (hero.isDefendingState())
    {
        renderer.drawText("DEFENDING", 390, 612, 18);
    }
}

// Draws the enemy panel.

void BattleScreen::drawEnemyPanel()
{
    renderer.setDrawColor(
        60,
        60,
        60,
        255
    );

    renderer.drawFilledRect(
        PANEL_X,
        ENEMY_PANEL_Y,
        PANEL_WIDTH,
        PANEL_HEIGHT
    );

    // Name

    renderer.drawText(
        enemy.getName().c_str(),
        70,
        52,
        26
    );

    // Health text

    std::string healthText =
        std::to_string(static_cast<int>(enemy.getHealth())) +
        " / " +
        std::to_string(static_cast<int>(enemy.getMaxHealth()));

    renderer.drawText(
        ("HP " + healthText).c_str(),
        70,
        85,
        18
    );

    enemyHealthBar.draw(renderer);

    // Mana text

    std::string manaText =
        std::to_string(static_cast<int>(enemy.getMana())) +
        " / " +
        std::to_string(static_cast<int>(enemy.getMaxMana()));

    renderer.drawText(
        ("MP " + manaText).c_str(),
        70,
        135,
        18
    );

    enemyManaBar.draw(renderer);

    if (enemy.isDefendingState())
    {
        renderer.drawText("DEFENDING", 390, 112, 18);
    }
}

void BattleScreen::handleInput(const InputState& input)
{
    const std::size_t selectionBeforeInput = menuSelection;
    const BattleScreenState stateBeforeInput = state;
    const float mouseX = input.mouseX;
    const float mouseY = input.mouseY;
    exitPointerHovered = exitButton.isHovered(mouseX, mouseY);
    const bool previousSelection = input.menuLeftPressed || input.menuUpPressed;
    const bool nextSelection = input.menuRightPressed || input.menuDownPressed;

    if (state == BattleScreenState::ACTIONS)
    {
        if (input.mouseMoved)
        {
            if (skillButton.isHovered(mouseX, mouseY)) menuSelection = 0;
            if (itemButton.isHovered(mouseX, mouseY)) menuSelection = 1;
            if (defendButton.isHovered(mouseX, mouseY)) menuSelection = 2;
        }

        if (previousSelection) menuSelection = (menuSelection + 2) % 3;
        if (nextSelection) menuSelection = (menuSelection + 1) % 3;

        skillButton.setHovered(menuSelection == 0);
        itemButton.setHovered(menuSelection == 1);
        defendButton.setHovered(menuSelection == 2);

        if (input.confirmPressed)
        {
            if (menuSelection == 0)
            {
                updateSkillButtons();
                state = BattleScreenState::SKILLS;
                menuSelection = 0;
            }
            else if (menuSelection == 1 && itemButton.isEnabled())
            {
                updateItemButtons();
                state = BattleScreenState::ITEMS;
                menuSelection = 0;
            }
            else if (menuSelection == 2)
            {
                performHeroDefense();
            }
        }
    }
    else if (state == BattleScreenState::SKILLS || state == BattleScreenState::ITEMS)
    {
        vector<Button>& buttons = state == BattleScreenState::SKILLS
                                    ? skillButtons
                                    : itemButtons;
        const size_t optionCount = buttons.size() + 1;

        if (input.mouseMoved)
        {
            for (size_t index = 0; index < buttons.size(); ++index)
            {
                if (buttons[index].isHovered(mouseX, mouseY)) menuSelection = index;
            }
            if (backButton.isHovered(mouseX, mouseY)) menuSelection = buttons.size();
        }

        if (previousSelection) menuSelection = (menuSelection + optionCount - 1) % optionCount;
        if (nextSelection) menuSelection = (menuSelection + 1) % optionCount;

        for (size_t index = 0; index < buttons.size(); ++index)
        {
            buttons[index].setHovered(menuSelection == index);
        }
        backButton.setHovered(menuSelection == buttons.size());

        if (input.cancelPressed ||
            (input.confirmPressed && menuSelection == buttons.size()))
        {
            emitAudio(AudioEvent::Cancel);
            state = BattleScreenState::ACTIONS;
            menuSelection = 0;
        }
        else if (input.confirmPressed &&
                 menuSelection < buttons.size() &&
                 buttons[menuSelection].isEnabled())
        {
            if (state == BattleScreenState::SKILLS)
            {
                performHeroSkill(menuSelection);
            }
            else
            {
                performHeroItem(menuSelection);
            }
            menuSelection = 0;
        }
    }
    else if (state == BattleScreenState::ENEMY_TURN)
    {
        continueButton.setHovered(true);
        if (input.confirmPressed) performEnemyTurn();
    }
    else if (state == BattleScreenState::FINISHED)
    {
        if (input.mouseMoved)
        {
            if (restartButton.isHovered(mouseX, mouseY)) menuSelection = 0;
            if (exitButton.isHovered(mouseX, mouseY)) menuSelection = 1;
        }

        if (previousSelection || nextSelection) menuSelection = (menuSelection + 1) % 2;
        restartButton.setHovered(menuSelection == 0);
        exitButton.setHovered(menuSelection == 1);

        if (input.confirmPressed)
        {
            if (menuSelection == 0) restartBattle();
            else closeRequested = true;
        }
    }

    if (input.primaryPressed)
    {
        // A press is true for one frame, so an action runs only once per click.
        if (state == BattleScreenState::ACTIONS)
        {
            if (skillButton.isClicked(input))
            {
                skillButton.setPressed(true);
                updateSkillButtons();
                state = BattleScreenState::SKILLS;
                menuSelection = 0;
            }

            if (itemButton.isClicked(input))
            {
                itemButton.setPressed(true);
                updateItemButtons();
                state = BattleScreenState::ITEMS;
                menuSelection = 0;
            }

            if (defendButton.isClicked(input))
            {
                defendButton.setPressed(true);
                performHeroDefense();
            }
        }
        else if (state == BattleScreenState::SKILLS)
        {
            for (size_t index = 0; index < skillButtons.size(); ++index)
            {
                if (skillButtons[index].isClicked(input))
                {
                    skillButtons[index].setPressed(true);
                    performHeroSkill(index);
                    break;
                }
            }

            if (backButton.isClicked(input)){
                backButton.setPressed(true);
                emitAudio(AudioEvent::Cancel);
                state = BattleScreenState::ACTIONS;
                menuSelection = 0;
            }
        }
        else if (state == BattleScreenState::ITEMS)
        {
            for (size_t index = 0; index < itemButtons.size(); ++index)
            {
                if (itemButtons[index].isClicked(input))
                {
                    itemButtons[index].setPressed(true);
                    performHeroItem(index);
                    break;
                }
            }

            if (backButton.isClicked(input))
            {
                backButton.setPressed(true);
                emitAudio(AudioEvent::Cancel);
                state = BattleScreenState::ACTIONS;
                menuSelection = 0;
            }
        }
        else if (state == BattleScreenState::ENEMY_TURN)
        {
            if (continueButton.isClicked(input))
            {
                continueButton.setPressed(true);
                performEnemyTurn();
            }
        }
        else if (state == BattleScreenState::FINISHED)
        {
            if (restartButton.isClicked(input))
            {
                restartButton.setPressed(true);
                restartBattle();
            }
            else if (exitButton.isClicked(input))
            {
                exitButton.setPressed(true);
                closeRequested = true;
            }
        }
    }

    if (input.primaryReleased)
    {
        // Release every visual pressed state when the primary button is released.
        skillButton.setPressed(false);
        for (Button& skillButton : skillButtons)
        {
            skillButton.setPressed(false);
        }
        for (Button& itemButton : itemButtons)
        {
            itemButton.setPressed(false);
        }
        itemButton.setPressed(false);
        defendButton.setPressed(false);
        backButton.setPressed(false);
        continueButton.setPressed(false);
        restartButton.setPressed(false);
        exitButton.setPressed(false);
    }

    const bool returnedToActions =
        (stateBeforeInput == BattleScreenState::SKILLS ||
         stateBeforeInput == BattleScreenState::ITEMS) &&
        state == BattleScreenState::ACTIONS;
    if (menuSelection != selectionBeforeInput && state == stateBeforeInput)
    {
        emitAudio(AudioEvent::MenuMove);
    }
    if (input.confirmPressed && stateBeforeInput != BattleScreenState::BULLET_HELL &&
        !returnedToActions)
    {
        emitAudio(AudioEvent::Confirm);
    }
    if (input.primaryPressed && state != stateBeforeInput && !returnedToActions)
    {
        emitAudio(AudioEvent::Confirm);
    }
}

void BattleScreen::performHeroSkill(size_t skillIndex)
{
    // Ask Battle to validate and execute the selected skill.
    string heroMessage;

    if (!battle.heroUseSkill(skillIndex, heroMessage))
    {
        battleMessage = heroMessage;
        return;
    }

    battleMessage = heroMessage;
    addBattleLog(battleMessage);
    state = BattleScreenState::ACTIONS;

    const Skill& selectedSkill = hero.getSkills()[skillIndex];
    startEffect(selectedSkill.getType() == SkillType::Healing
                    ? static_cast<int>(VisualEffect::HERO_HEAL)
                    : static_cast<int>(VisualEffect::ENEMY_HIT));

    if (battle.hasEnded())
    {
        state = BattleScreenState::FINISHED;
        battleMessage += enemy.isAlive() ? "  Defeat!" : "  Victory!";
        addBattleLog(enemy.isAlive() ? "Defeat!" : "Victory!");
        emitAudio(enemy.isAlive() ? AudioEvent::GameOver : AudioEvent::Victory);
    }
    else
    {
        state = BattleScreenState::ENEMY_TURN;
    }
}

void BattleScreen::performHeroDefense()
{
    // Defense finishes the hero action and passes control to the enemy.
    battle.heroDefend(battleMessage);
    addBattleLog(battleMessage);
    startEffect(static_cast<int>(VisualEffect::HERO_DEFEND));
    state = BattleScreenState::ENEMY_TURN;
}

void BattleScreen::performHeroItem(size_t itemIndex)
{
    // Invalid item use keeps the item screen open and shows the reason.
    string heroMessage;

    if (!battle.heroUseItem(itemIndex, heroMessage))
    {
        battleMessage = heroMessage;
        return;
    }

    battleMessage = heroMessage;
    addBattleLog(battleMessage);
    startEffect(static_cast<int>(VisualEffect::HERO_ITEM));
    updateItemButtons();
    state = BattleScreenState::ENEMY_TURN;
}

void BattleScreen::performEnemyTurn()
{
    // Some enemy turns start Bullet Hell instead of resolving immediately.
    if (battle.startEnemyBulletHell(battleMessage))
    {
        addBattleLog(battleMessage);
        state = BattleScreenState::BULLET_HELL;
        return;
    }

    const double heroHealthBefore = hero.getHealth();
    battle.enemyTurn(battleMessage);
    addBattleLog(battleMessage);

    startEffect(hero.getHealth() < heroHealthBefore
                    ? static_cast<int>(VisualEffect::HERO_HIT)
                    : static_cast<int>(VisualEffect::ENEMY_DEFEND));

    if (!hero.isAlive())
    {
        state = BattleScreenState::GAME_OVER;
        startEffect(static_cast<int>(VisualEffect::GAME_OVER));
        addBattleLog("Defeat!");
        emitAudio(AudioEvent::GameOver);
    }
    else
    {
        state = BattleScreenState::ACTIONS;
    }
}

void BattleScreen::drawBulletHell()
{
    // Convert arena-local positions into positions inside the game window.
    const Arena& arena = battle.getBulletHellArena();
    const float arenaX = BULLET_HELL_X +
        (DEFAULT_BULLET_HELL_WIDTH - arena.getWidth()) / 2.0f;
    const float arenaY = BULLET_HELL_Y +
        (DEFAULT_BULLET_HELL_HEIGHT - arena.getHeight()) / 2.0f;

    renderer.setDrawColor(8, 8, 12, 255);
    renderer.drawFilledRect(
        arenaX,
        arenaY,
        arena.getWidth(),
        arena.getHeight());

    renderer.setDrawColor(240, 240, 240, 255);
    renderer.drawRect(
        arenaX,
        arenaY,
        arena.getWidth(),
        arena.getHeight());

    const float warningTime = arena.getWarningTimeRemaining();
    if (warningTime > 0.0f)
    {
        const float bandWidth = arena.getWidth() / 3.0f;
        const float bandX = arenaX + bandWidth;
        const bool bright = static_cast<int>(warningTime * 4.0f) % 2 == 1;

        renderer.setDrawColor(245, 136, 35, bright ? 110 : 35);
        renderer.drawFilledRect(bandX, arenaY, bandWidth, arena.getHeight());
        renderer.setDrawColor(255, 179, 65, bright ? 255 : 95);
        renderer.drawRect(bandX, arenaY, bandWidth, arena.getHeight());
        if (bright)
        {
            renderer.drawText("!", bandX + bandWidth / 2.0f - 4.0f,
                              arenaY + (arena.getHeight() - 28.0f) / 2.0f, 28);
        }
    }

    const Soul& soul = arena.getSoul();
    if (soul.canTakeDamage())
    {
        renderer.setDrawColor(235, 55, 70, 255);
    }
    else
    {
        renderer.setDrawColor(255, 220, 70, 255);
    }

    if (soul.canShoot())
    {
        const float left = arenaX + soul.getX();
        const float right = left + soul.getSize();
        const float top = arenaY + soul.getY();
        const float bottom = top + soul.getSize();
        const float centerX = (left + right) / 2.0f;
        const float centerY = (top + bottom) / 2.0f;
        switch (soul.getDirection())
        {
            case SoulDirection::Up:
                renderer.drawFilledTriangle(centerX, top, left, bottom, right, bottom);
                break;
            case SoulDirection::Down:
                renderer.drawFilledTriangle(centerX, bottom, right, top, left, top);
                break;
            case SoulDirection::Left:
                renderer.drawFilledTriangle(left, centerY, right, bottom, right, top);
                break;
            case SoulDirection::Right:
                renderer.drawFilledTriangle(right, centerY, left, top, left, bottom);
                break;
        }
    }
    else
    {
        renderer.drawFilledRect(
            arenaX + soul.getX(), arenaY + soul.getY(),
            soul.getSize(), soul.getSize());
    }

    renderer.setDrawColor(145, 75, 225, 255);
    for (const Bullet& bullet : arena.getBullets())
    {
        renderer.drawFilledRect(
            arenaX + bullet.getX(),
            arenaY + bullet.getY(),
            bullet.getSize(),
            bullet.getHeight());
    }

    for (const Target& target : arena.getTargets())
    {
        renderer.setDrawColor(62, 22, 82, 255);
        renderer.drawFilledRect(arenaX + target.getX(), arenaY + target.getY(),
                                target.getSize(), target.getSize());
    }

    renderer.setDrawColor(255, 235, 120, 255);
    for (const SoulProjectile& projectile : arena.getSoulProjectiles())
    {
        renderer.drawFilledRect(arenaX + projectile.getX(), arenaY + projectile.getY(),
                                projectile.getSize(), projectile.getSize());
    }

    renderer.drawText(soul.canShoot()
                          ? "MOVE: WASD / ARROWS  AIM: SPACE + DIRECTION  SHOOT: Z"
                          : "DODGE!  WASD / ARROW KEYS",
                      arenaX, 220, 18);
}

void BattleScreen::restartBattle()
{
    // Reset both the battle model and the temporary interface state.
    battle.reset();
    battleMessage.clear();
    battleLog.clear();
    addBattleLog("Battle restarted. Archangel's turn.");
    activeEffect = VisualEffect::NONE;
    menuSelection = 0;
    updateSkillButtons();
    updateItemButtons();
    state = BattleScreenState::ACTIONS;
    emitAudio(AudioEvent::Restart);
}

void BattleScreen::emitAudio(AudioEvent event)
{
    if (audioEvents != nullptr) audioEvents->emit(event);
}

bool BattleScreen::shouldClose() const
{
    // main.cpp reads this flag and owns the application loop shutdown.
    return closeRequested;
}

// Draws the action slots, even for future ones.

void BattleScreen::drawActionSlots()
{

    skillButton.draw(renderer);

    itemButton.draw(renderer);

    defendButton.draw(renderer);
}

void BattleScreen::addBattleLog(const string& message)
{
    // Keep only the latest messages so they fit inside the log panel.
    battleLog.push_back(message);

    constexpr size_t MAX_LOG_ENTRIES = 4;
    if (battleLog.size() > MAX_LOG_ENTRIES)
    {
        battleLog.erase(battleLog.begin());
    }
}

void BattleScreen::drawBattleLog()
{
    // Draw each message on a separate line.
    renderer.drawText("BATTLE LOG", 70, 210, 16);

    for (size_t index = 0; index < battleLog.size(); ++index)
    {
        renderer.drawText(battleLog[index].c_str(), 70, 240 + index * 24, 16);
    }
}

void BattleScreen::drawTurnIndicator()
{
    // Select a label that describes the current battle phase.
    const char* turnText = "ARCHANGEL'S TURN";

    if (state == BattleScreenState::ENEMY_TURN)
    {
        turnText = "LEVIATHAN'S TURN";
    }
    else if (state == BattleScreenState::BULLET_HELL)
    {
        turnText = "LEVIATHAN'S ATTACK";
    }
    else if (state == BattleScreenState::GAME_OVER || state == BattleScreenState::FINISHED)
    {
        turnText = enemy.isAlive() ? "DEFEAT" : "VICTORY";
    }

    renderer.drawText(turnText, 900, 210, 18);
}

void BattleScreen::startEffect(int effect)
{
    // Store the effect and the timestamp at which it should disappear.
    activeEffect = static_cast<VisualEffect>(effect);
    effectEndsAt = currentTimeMilliseconds() +
        (activeEffect == VisualEffect::GAME_OVER ? GAME_OVER_DURATION_MS : EFFECT_DURATION_MS);
}

void BattleScreen::drawBattleEffect()
{
    // Expired effects are cleared before anything is drawn.
    if (activeEffect == VisualEffect::NONE)
    {
        return;
    }

    if (currentTimeMilliseconds() >= effectEndsAt)
    {
        activeEffect = VisualEffect::NONE;
        return;
    }

    const char* label = "IMPACT!";
    std::uint8_t red = 190;
    std::uint8_t green = 60;
    std::uint8_t blue = 60;

    if (activeEffect == VisualEffect::GAME_OVER)
    {
        label = "GAME OVER";
    }
    else if (activeEffect == VisualEffect::HERO_HEAL)
    {
        label = "HEALING!";
        red = 50;
        green = 160;
        blue = 90;
    }
    else if (activeEffect == VisualEffect::HERO_ITEM)
    {
        label = "ITEM USED!";
        red = 210;
        green = 160;
        blue = 50;
    }
    else if (activeEffect == VisualEffect::HERO_DEFEND ||
             activeEffect == VisualEffect::ENEMY_DEFEND)
    {
        label = "DEFENSE!";
        red = 55;
        green = 110;
        blue = 190;
    }

    float effectX = 520.0f;
    float effectY = 340.0f;

    if (state == BattleScreenState::BULLET_HELL)
    {
        // Place hit feedback beside the arena so it does not cover gameplay.
        effectX = BULLET_HELL_X + DEFAULT_BULLET_HELL_WIDTH + 20.0f;
        effectY = BULLET_HELL_Y + (DEFAULT_BULLET_HELL_HEIGHT - 70.0f) / 2.0f;
    }

    renderer.setDrawColor(red, green, blue, 255);
    renderer.drawFilledRect(effectX, effectY, 240, 70);
    renderer.drawText(label, effectX + 50.0f, effectY + 20.0f, 24);
}

void BattleScreen::drawBottom()
{
    // Draw the shared lower panel used by the skill and item menus.
    // Hero status
    drawHeroPanel();

    // Back button
    backButton.draw(renderer);

    if (state == BattleScreenState::ITEMS)
    {
        bool hasUsableItem = false;
        const vector<InventorySlot>& slots = hero.getInventory().getSlots();

        for (size_t index = 0; index < slots.size(); ++index)
        {
            hasUsableItem = hasUsableItem || hero.canUseItem(index);
        }

        if (slots.empty())
        {
            renderer.drawText("NO ITEMS", 530, 510, 20);
        }
        else if (!hasUsableItem)
        {
            renderer.drawText("HP AND MP ARE FULL", 530, 510, 20);
        }
    }

    vector<Button>& buttons = state == BattleScreenState::SKILLS
                                ? skillButtons
                                : itemButtons;
    for (Button& button : buttons)
    {
        button.draw(renderer);
    }
}

// Rebuilds the skill controls from the hero's current skill list.

void BattleScreen::updateSkillButtons()
{
    const vector<Skill>& skills = hero.getSkills();
    skillButtons.clear();
    skillButtons.reserve(skills.size());

    for (size_t index = 0; index < skills.size(); ++index)
    {
        const float x = index % 2 == 0 ? 530.0f : 880.0f;
        const float y = SKILL_BUTTON_Y + (index / 2) * (SKILL_BUTTON_HEIGHT + 10.0f);
        const Skill& skill = skills[index];

        skillButtons.emplace_back(
            x,
            y,
            300,
            SKILL_BUTTON_HEIGHT,
            skill.getName() + " - " + to_string(skill.getManaCost()) + " MP"
        );

        skillButtons.back().setEnabled(hero.hasEnoughMana(skill.getManaCost()));
    }
}

void BattleScreen::updateItemButtons()
{
    // Rebuild the controls because quantities and usability can change.
    const vector<InventorySlot>& slots = hero.getInventory().getSlots();
    itemButtons.clear();
    itemButtons.reserve(slots.size());

    for (size_t index = 0; index < slots.size(); ++index)
    {
        const float x = index % 2 == 0 ? 530.0f : 880.0f;
        const float y = SKILL_BUTTON_Y + (index / 2) * (SKILL_BUTTON_HEIGHT + 10.0f);
        const InventorySlot& slot = slots[index];
        const Item& item = slot.item;

        itemButtons.emplace_back(
            x,
            y,
            300,
            SKILL_BUTTON_HEIGHT,
            item.getName() + " x" + to_string(slot.quantity) +
                " HP" + to_string(static_cast<int>(item.getHealthRestore())) +
                " MP" + to_string(item.getManaRestore())
        );

        const bool usable = hero.canUseItem(index);
        itemButtons.back().setEnabled(usable);
    }

    // The inventory remains accessible even when every item is temporarily
    // unusable, so the player can inspect quantities and effects.
    itemButton.setEnabled(!slots.empty());
}
