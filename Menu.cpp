#include "Menu.h"

Menu::Menu() {
    mainMenuSelection = 0;
    charSelectionP1 = 0;
    charSelectionP2 = 0;
    p1Confirmed = false;
    p2Confirmed = false;
    font = GetFontDefault();
}

Menu::~Menu() {
}

bool Menu::UpdateMainMenu() {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP) ||
        IsGamepadButtonPressed(1, GAMEPAD_BUTTON_LEFT_FACE_UP)) {
        mainMenuSelection = (mainMenuSelection - 1 + 2) % 2;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN) ||
        IsGamepadButtonPressed(1, GAMEPAD_BUTTON_LEFT_FACE_DOWN)) {
        mainMenuSelection = (mainMenuSelection + 1) % 2;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
        IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) {
        if (mainMenuSelection == 0) return true;
        else exit(0);
    }

    return false;
}

void Menu::DrawMainMenu() {
    ClearBackground(BLACK);
    DrawText("FIGHTING GAME", 600, 200, 60, YELLOW);
    DrawText("START GAME", 800, 400, 40, mainMenuSelection == 0 ? GREEN : WHITE);
    DrawText("EXIT", 800, 500, 40, mainMenuSelection == 1 ? GREEN : WHITE);
    DrawText("Use D-PAD/WASD to navigate, A/Enter to select", 500, 700, 25, GRAY);
}

bool Menu::UpdateCharacterSelect(Player& player1, Player& player2) {
    // ИГРОК 1 выбирает отдельно
    if (!p1Confirmed) {
        if ((IsKeyPressed(KEY_D) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) && !p2Confirmed) {
            charSelectionP1 = (charSelectionP1 + 1) % 2;
        }
        if ((IsKeyPressed(KEY_A) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT)) && !p2Confirmed) {
            charSelectionP1 = (charSelectionP1 - 1 + 2) % 2;
        }
        if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
            IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) && !p2Confirmed) {
            p1Confirmed = true;
        }

        // Отмена выбора игрока 1
        if (p1Confirmed && (IsKeyPressed(KEY_BACKSPACE) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT))) {
            p1Confirmed = false;
        }
    }

    // ИГРОК 2 выбирает отдельно (только после подтверждения игрока 1)
    if (p1Confirmed && !p2Confirmed) {
        if (IsKeyPressed(KEY_RIGHT) || IsGamepadButtonPressed(1, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) {
            charSelectionP2 = (charSelectionP2 + 1) % 2;
        }
        if (IsKeyPressed(KEY_LEFT) || IsGamepadButtonPressed(1, GAMEPAD_BUTTON_LEFT_FACE_LEFT)) {
            charSelectionP2 = (charSelectionP2 - 1 + 2) % 2;
        }
        if (IsKeyPressed(KEY_RIGHT_SHIFT) || IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) {
            p2Confirmed = true;
        }

        // Отмена выбора игрока 2
        if (p2Confirmed && (IsKeyPressed(KEY_BACKSPACE) || IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_LEFT))) {
            p2Confirmed = false;
        }
    }

    // Оба подтвердили - начинаем игру
    if (p1Confirmed && p2Confirmed) {
        // Применяем выбранных персонажей
        player1 = Player(0, true);
        player2 = Player(1, false);

        p1Confirmed = false;
        p2Confirmed = false;
        return true;
    }

    return false;
}

void Menu::DrawCharacterSelect() {
    ClearBackground(BLACK);
    DrawText("SELECT YOUR CHARACTER", 500, 100, 40, YELLOW);

    // Игрок 1
    DrawText("PLAYER 1", 400, 200, 30, RED);
    DrawCharacterPreview(400, 250, IntToCharacterType(charSelectionP1), true, p1Confirmed);
    if (!p1Confirmed) {
        DrawText("Use A/D to choose", 350, 550, 20, GRAY);
        DrawText("Press ENTER to confirm", 350, 580, 20, GRAY);
    }
    else {
        DrawText("READY! Press BACKSPACE to cancel", 300, 550, 20, GREEN);
    }

    // Игрок 2 (активно только после выбора игрока 1)
    DrawText("PLAYER 2", 1200, 200, 30, BLUE);
    DrawCharacterPreview(1200, 250, IntToCharacterType(charSelectionP2), false, p2Confirmed);

    if (p1Confirmed) {
        if (!p2Confirmed) {
            DrawText("Use LEFT/RIGHT to choose", 1150, 550, 20, GRAY);
            DrawText("Press R.SHIFT to confirm", 1150, 580, 20, GRAY);
        }
        else {
            DrawText("READY! Press BACKSPACE to cancel", 1100, 550, 20, GREEN);
        }
    }
    else {
        DrawText("Wait for PLAYER 1...", 1150, 550, 20, DARKGRAY);
    }

    if (p1Confirmed && p2Confirmed) {
        DrawText("Press any key to start fight!", 700, 700, 30, GREEN);
    }
}

void Menu::DrawCharacterPreview(float x, float y, CharacterType type, bool facingRight, bool confirmed) {
    Color color = (type == WARRIOR) ? RED : BLUE;
    const char* name = (type == WARRIOR) ? "WARRIOR" : "NINJA";

    Color borderColor = confirmed ? GREEN : WHITE;
    DrawRectangleLines(x - 20, y - 20, 240, 360, borderColor);

    // Большой прямоугольник для превью
    DrawRectangle(x, y, 200, 300, color);

    // Стрелка направления
    float dirX = facingRight ? x + 160 : x + 40;
    DrawTriangle(
        { dirX, y + 150 },
        { dirX + (facingRight ? -20 : 20), y + 130 },
        { dirX + (facingRight ? -20 : 20), y + 170 },
        WHITE
    );

    DrawText(name, x + 50, y + 320, 25, WHITE);
}

CharacterType Menu::IntToCharacterType(int index) {
    switch (index) {
    case 0: return WARRIOR;
    case 1: return NINJA;
    default: return WARRIOR;
    }
}