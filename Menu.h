#ifndef MENU_H
#define MENU_H

#include "raylib.h"
#include "Player.h"
#include <vector>

class Menu {
private:
    int mainMenuSelection;
    int charSelectionP1;
    int charSelectionP2;
    bool p1Confirmed;
    bool p2Confirmed;
    Texture2D background;
    Font font;

public:
    Menu();
    ~Menu();

    // Главное меню
    bool UpdateMainMenu();
    void DrawMainMenu();

    // Меню выбора персонажей
    bool UpdateCharacterSelect(Player& player1, Player& player2);
    void DrawCharacterSelect();

    // Вспомогательные методы
    void DrawCharacterPreview(float x, float y, CharacterType type, bool facingRight, bool confirmed);
    CharacterType IntToCharacterType(int index);
};

#endif