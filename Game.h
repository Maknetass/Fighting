#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "Menu.h"
#include "Player.h"
#include <vector>

enum GameState {
    MAIN_MENU,
    CHARACTER_SELECT,
    FIGHT,
    ROUND_OVER,
    GAME_OVER
};

class Game {
private:
    GameState currentState;
    Menu menu;
    Player player1, player2;
    int player1Wins, player2Wins;
    int currentRound;
    float roundTimer;
    Texture2D background;

public:
    Game();
    ~Game();
    void Run();
    void Update();
    void Draw();
    void StartRound();
    void CheckRoundEnd();
    void ResetRound();
};

#endif