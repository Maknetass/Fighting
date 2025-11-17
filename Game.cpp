#include "Game.h"
#include "Menu.h"
#include "Player.h"
#include "Collision.h"
#include <cmath>

struct AttackEffect { Vector2 position; float timer; Color color; };
static std::vector<AttackEffect> attackEffects;
static Vector2 healthPackPos = { -100, -100 };
static float healthPackTimer = 0;
static bool healthPackActive = false;

Game::Game() {
    // Фуллскрин режим
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(1920, 1080, "2D Fighting Game");
    SetTargetFPS(60);
    ToggleFullscreen();

    currentState = MAIN_MENU;
    player1Wins = 0;
    player2Wins = 0;
    currentRound = 1;
    roundTimer = 60.0f;

    player1 = Player(0, true);
    player2 = Player(1, false);
}

Game::~Game() {
    CloseWindow();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
}

void Game::Update() {
    switch (currentState) {
    case MAIN_MENU:
        if (menu.UpdateMainMenu()) {
            currentState = CHARACTER_SELECT;
        }
        break;

    case CHARACTER_SELECT:
        if (menu.UpdateCharacterSelect(player1, player2)) {
            currentState = FIGHT;
            StartRound();
        }
        break;

    case FIGHT:
        for (int i = attackEffects.size() - 1; i >= 0; i--) {
            attackEffects[i].timer -= GetFrameTime();
            if (attackEffects[i].timer <= 0) attackEffects.erase(attackEffects.begin() + i);
        }

        healthPackTimer -= GetFrameTime();
        if (healthPackTimer <= 0 && !healthPackActive) {
            healthPackPos = { (float)GetRandomValue(300, 1620), 700 };
            healthPackActive = true;
            healthPackTimer = 15.0f;
        }

        if (healthPackActive) {
            Rectangle hpRect = { healthPackPos.x - 25, healthPackPos.y - 25, 50, 50 };
            if (CheckCollisionRecs(player1.GetHitbox(), hpRect)) {
                player1.TakeDamage(-30, false);
                healthPackActive = false;
            }
            if (CheckCollisionRecs(player2.GetHitbox(), hpRect)) {
                player2.TakeDamage(-30, false);
                healthPackActive = false;
            }
        }

        player1.Update();
        player2.Update();
        // Обработка коллизий между игроками - С СОСКАЛЬЗЫВАНИЕМ
        if (CheckCollisionRecs(player1.GetHitbox(), player2.GetHitbox())) {
            // Получаем текущие хитбоксы и позиции
            Rectangle rect1 = player1.GetHitbox();
            Rectangle rect2 = player2.GetHitbox();
            Vector2 pos1 = player1.GetPosition();
            Vector2 pos2 = player2.GetPosition();

            // Получаем информацию о том, кто на земле
            bool isGrounded1 = true; // Нужно добавить метод GetIsGrounded() в Player
            bool isGrounded2 = true; // Нужно добавить метод GetIsGrounded() в Player

            // Используем улучшенный PreventOverlap с соскальзыванием
            Collision::PreventOverlap(rect1, rect2, pos1, pos2, isGrounded1, isGrounded2);

            // Устанавливаем новые позиции
            player1.SetPosition(pos1.x, pos1.y);
            player2.SetPosition(pos2.x, pos2.y);
        }

        // Атака игрока 1
        if (player1.IsAttacking() && !player2.IsInvulnerable()) {
            Rectangle attackHitbox = player1.GetAttackHitbox();
            if (CheckCollisionRecs(attackHitbox, player2.GetHitbox())) {
                // Эффект попадания
                AttackEffect effect;
                effect.position = {
                    attackHitbox.x + attackHitbox.width / 2,
                    attackHitbox.y + attackHitbox.height / 2
                };
                effect.timer = 0.5f;
                effect.color = player1.IsKicking() ? RED : YELLOW;
                attackEffects.push_back(effect);

                // Проверка атаки со спины
                bool fromBehind = Collision::IsBackAttack(player1.GetHitbox(), player2.GetHitbox(), player2.IsFacingRight());
                float damage = player1.GetAttackDamage();

                // Наносим урон
                player2.TakeDamage(damage, fromBehind);

                // Отбрасывание только от пинка
                if (player1.IsKicking()) {
                    Vector2 knockback = Collision::CalculateKnockback(player1.GetHitbox(), player2.GetHitbox(), player1.GetKnockbackForce());
                    player2.ApplyKnockback(knockback);
                }
            }
        }

        // Атака игрока 2
        if (player2.IsAttacking() && !player1.IsInvulnerable()) {
            Rectangle attackHitbox = player2.GetAttackHitbox();
            if (CheckCollisionRecs(attackHitbox, player1.GetHitbox())) {
                // Эффект попадания
                AttackEffect effect;
                effect.position = {
                    attackHitbox.x + attackHitbox.width / 2,
                    attackHitbox.y + attackHitbox.height / 2
                };
                effect.timer = 0.5f;
                effect.color = player2.IsKicking() ? RED : YELLOW;
                attackEffects.push_back(effect);

                // Проверка атаки со спины
                bool fromBehind = Collision::IsBackAttack(player1.GetHitbox(), player1.GetHitbox(), player1.IsFacingRight());
                float damage = player2.GetAttackDamage();

                // Наносим урон
                player1.TakeDamage(damage, fromBehind);

                // Отбрасывание только от пинка
                if (player2.IsKicking()) {
                    Vector2 knockback = Collision::CalculateKnockback(player2.GetHitbox(), player1.GetHitbox(), player2.GetKnockbackForce());
                    player1.ApplyKnockback(knockback);
                }
            }
        }

        roundTimer -= GetFrameTime();
        CheckRoundEnd();
        break;

    case ROUND_OVER:
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
            IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
            IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            currentRound++;
            if (player1Wins >= 2 || player2Wins >= 2 || currentRound > 3) {
                currentState = GAME_OVER;
            }
            else {
                currentState = FIGHT;
                StartRound();
            }
        }
        break;

    case GAME_OVER:
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
            IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) ||
            IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            currentState = MAIN_MENU;
            player1Wins = 0;
            player2Wins = 0;
            currentRound = 1;
        }
        break;
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(BLACK);

    float player1HealthWidth;
    float player2HealthWidth;

    switch (currentState) {
    case MAIN_MENU:
        menu.DrawMainMenu();
        break;

    case CHARACTER_SELECT:
        menu.DrawCharacterSelect();
        break;

    case FIGHT:
        // Фон для фуллскрина
        DrawRectangle(0, 0, 1920, 1080, DARKBROWN);
        DrawRectangle(0, 800, 1920, 280, BROWN);

        if (healthPackActive) {
            DrawCircleV(healthPackPos, 25, GREEN);
            DrawText("+", healthPackPos.x - 8, healthPackPos.y - 12, 30, WHITE);
        }

        // Эффекты попаданий
        for (auto& effect : attackEffects) {
            DrawCircleV(effect.position, 40, ColorAlpha(effect.color, effect.timer / 0.5f));
            DrawCircleLines((int)effect.position.x, (int)effect.position.y, 40, ColorAlpha(WHITE, effect.timer / 0.5f));
        }

        player1.Draw();
        player2.Draw();

        // UI для фуллскрина
        DrawText(TextFormat("PLAYER 1: %d", player1Wins), 100, 40, 30, RED);
        DrawText(TextFormat("PLAYER 2: %d", player2Wins), 1520, 40, 30, BLUE);
        DrawText(TextFormat("Round: %d", currentRound), 860, 40, 30, WHITE);
        DrawText(TextFormat("Time: %.1f", roundTimer), 860, 80, 30, WHITE);

        // Полоски здоровья большего размера (теперь 200 HP)
        DrawRectangle(100, 120, 400, 30, BLACK);
        DrawRectangle(1420, 120, 400, 30, BLACK);


        player1HealthWidth = player1.GetHealth() * 2;
        player2HealthWidth = player2.GetHealth() * 2;
        // Здоровье игрока 1 - ИСПРАВЛЕНО: объявляем переменные в начале case
        DrawRectangle(100, 120, player1HealthWidth, 30, RED);
        DrawText(TextFormat("%d/%d", (int)player1.GetHealth(), (int)player1.GetMaxHealth()), 250, 125, 20, WHITE);

        // Здоровье игрока 2 - ИСПРАВЛЕНО: объявляем переменные в начале case
        DrawRectangle(1420, 120, player2HealthWidth, 30, BLUE);
        DrawText(TextFormat("%d/%d", (int)player2.GetHealth(), (int)player2.GetMaxHealth()), 1570, 125, 20, WHITE);

        // Отображение управления
        DrawText("PLAYER 1: WASD-Move, SPACE-Jump, F-Punch, G-Kick, H-Block", 100, 950, 20, RED);
        DrawText("PLAYER 2: ARROWS-Move, R.CTRL-Jump, 1-Punch, 2-Kick, 3-Block", 100, 980, 20, BLUE);
        DrawText("YELLOW=PUNCH (8 dmg)  RED=KICK (12 dmg)  GREEN=Health Pack (+30 HP)", 100, 1010, 20, WHITE);
        break;

    case ROUND_OVER:
        DrawText("ROUND OVER!", 760, 500, 50, YELLOW);
        DrawText("Press A/Enter to continue", 720, 580, 30, WHITE);
        break;

    case GAME_OVER:
        DrawText("GAME OVER!", 760, 500, 50, YELLOW);
        if (player1Wins > player2Wins) {
            DrawText("PLAYER 1 WINS!", 720, 580, 40, RED);
        }
        else {
            DrawText("PLAYER 2 WINS!", 720, 580, 40, BLUE);
        }
        DrawText("Press A/Enter to return to menu", 620, 650, 30, WHITE);
        break;
    }

    EndDrawing();
}

void Game::StartRound() {
    player1.Reset();
    player2.Reset();
    roundTimer = 60.0f;
    player1.SetPosition(400, 700);
    player2.SetPosition(1520, 700);
}

void Game::CheckRoundEnd() {
    if (player1.GetHealth() <= 0 || player2.GetHealth() <= 0 || roundTimer <= 0) {
        if (player1.GetHealth() > player2.GetHealth()) {
            player1Wins++;
        }
        else if (player2.GetHealth() > player1.GetHealth()) {
            player2Wins++;
        }
        currentState = ROUND_OVER;
    }
}

void Game::ResetRound() {
    player1.Reset();
    player2.Reset();
    roundTimer = 60.0f;
}