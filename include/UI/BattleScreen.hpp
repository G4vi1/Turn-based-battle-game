#ifndef BATTLE_SCREEN_HPP
#define BATTLE_SCREEN_HPP

#include "Renderer.hpp"
#include "Button.hpp"
#include "InputState.hpp"
#include <cstdint>
#include <string>
#include <vector>
#include "HealthBar.hpp"
#include "Battle.hpp"
#include "Audio/AudioEvent.hpp"

class AudioEventQueue;

class BattleScreen
{
public:

    BattleScreen(
        Renderer& renderer,
        Battle& battle,
        AudioEventQueue* audioEvents = nullptr
    );

    void draw();

    // Advances real-time states, including the Bullet Hell phase.
    void update(float deltaTime, const InputState& input);

    void handleInput(const InputState& input);

    bool shouldClose() const;

private:

    void drawBackground();
    void drawHeroPanel();
    void drawEnemyPanel();
    void drawActionSlots();
    void drawBottom();
    void updateSkillButtons();
    void updateItemButtons();
    void drawBattleLog();
    void drawTurnIndicator();
    void drawBattleEffect();
    void drawBulletHell();
    void performHeroSkill(std::size_t skillIndex);
    void performHeroItem(std::size_t itemIndex);
    void performHeroDefense();
    void performEnemyTurn();
    void restartBattle();
    void addBattleLog(const std::string& message);
    void startEffect(int effect);
    void emitAudio(AudioEvent event);

    Renderer& renderer;

    Battle& battle;
    Character& hero;
    Character& enemy;
    AudioEventQueue* audioEvents;
    std::string battleMessage;
    std::vector<std::string> battleLog;

    enum class VisualEffect
    {
        NONE,
        HERO_HIT,
        GAME_OVER,
        ENEMY_HIT,
        HERO_HEAL,
        HERO_ITEM,
        HERO_DEFEND,
        ENEMY_DEFEND
    };

    VisualEffect activeEffect = VisualEffect::NONE;
    std::uint64_t effectEndsAt = 0;

    HealthBar heroHealthBar;
    HealthBar heroManaBar;

    HealthBar enemyHealthBar;
    HealthBar enemyManaBar;

//Buttons for the action slots.

    Button skillButton;

    //Skillbuttons

    std::vector<Button> skillButtons;
    std::vector<Button> itemButtons;

    Button defendButton;
    Button itemButton;
    Button backButton;
    Button continueButton;
    Button restartButton;
    Button exitButton;
    

    enum class BattleScreenState{
        ACTIONS,
        SKILLS,
        ITEMS,
        ENEMY_TURN,
        BULLET_HELL,
        GAME_OVER,
        FINISHED
    };

    BattleScreenState state = BattleScreenState::ACTIONS;
    std::size_t menuSelection = 0;

    bool exitPointerHovered = false;
    bool closeRequested = false;
    int lastMovementDirection = 0;
};

#endif
