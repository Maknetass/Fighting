#include "Collision.h"
#include <cmath>

namespace Collision {

    bool CheckRectRect(const Rectangle& rect1, const Rectangle& rect2) {
        return CheckCollisionRecs(rect1, rect2);
    }

    bool CheckAttackHit(const Rectangle& attacker, const Rectangle& defender, bool attackerFacingRight) {
        if (!CheckCollisionRecs(attacker, defender)) {
            return false;
        }

        if (attackerFacingRight && attacker.x < defender.x) {
            return true;
        }
        if (!attackerFacingRight && attacker.x > defender.x) {
            return true;
        }

        return false;
    }

    Vector2 CalculateKnockback(const Rectangle& attacker, const Rectangle& defender, float force) {
        Vector2 direction = { 0, 0 };

        if (attacker.x < defender.x) {
            direction.x = force;
        }
        else {
            direction.x = -force;
        }

        direction.y = -force * 0.3f;
        return direction;
    }

    void ResolveCollision(Rectangle& rect1, Rectangle& rect2, Vector2& vel1, Vector2& vel2) {
        if (!CheckCollisionRecs(rect1, rect2)) return;

        // Вычисляем перекрытия
        float overlapLeft = (rect1.x + rect1.width) - rect2.x;
        float overlapRight = (rect2.x + rect2.width) - rect1.x;
        float overlapTop = (rect1.y + rect1.height) - rect2.y;
        float overlapBottom = (rect2.y + rect2.height) - rect1.y;

        // Находим минимальное перекрытие
        float minOverlapX = (fabsf(overlapLeft) < fabsf(overlapRight)) ? overlapLeft : overlapRight;
        float minOverlapY = (fabsf(overlapTop) < fabsf(overlapBottom)) ? overlapTop : overlapBottom;

        if (fabsf(minOverlapX) < fabsf(minOverlapY)) {
            // Разрешаем по X
            rect1.x -= minOverlapX * 0.5f;
            rect2.x += minOverlapX * 0.5f;

            // Останавливаем горизонтальное движение
            if (minOverlapX > 0 && vel1.x > 0) vel1.x = 0;
            if (minOverlapX < 0 && vel1.x < 0) vel1.x = 0;
            if (minOverlapX > 0 && vel2.x < 0) vel2.x = 0;
            if (minOverlapX < 0 && vel2.x > 0) vel2.x = 0;
        }
        else {
            // Разрешаем по Y
            rect1.y -= minOverlapY * 0.5f;
            rect2.y += minOverlapY * 0.5f;

            // Останавливаем вертикальное движение
            if (minOverlapY > 0 && vel1.y > 0) vel1.y = 0;
            if (minOverlapY < 0 && vel1.y < 0) vel1.y = 0;
            if (minOverlapY > 0 && vel2.y < 0) vel2.y = 0;
            if (minOverlapY < 0 && vel2.y > 0) vel2.y = 0;
        }
    }

    bool IsBackAttack(const Rectangle& attacker, const Rectangle& defender, bool defenderFacingRight) {
        if (defenderFacingRight && attacker.x > defender.x) {
            return true;
        }
        if (!defenderFacingRight && attacker.x < defender.x) {
            return true;
        }
        return false;
    }

    void PreventOverlap(Rectangle& rect1, Rectangle& rect2, Vector2& pos1, Vector2& pos2, bool& isGrounded1, bool& isGrounded2) {
        if (!CheckCollisionRecs(rect1, rect2)) return;

        // Вычисляем перекрытия
        float overlapLeft = (rect1.x + rect1.width) - rect2.x;
        float overlapRight = (rect2.x + rect2.width) - rect1.x;
        float overlapTop = (rect1.y + rect1.height) - rect2.y;
        float overlapBottom = (rect2.y + rect2.height) - rect1.y;

        // Определяем, кто сверху, а кто снизу
        bool player1OnTop = (overlapTop > 0 && overlapTop < overlapBottom);
        bool player2OnTop = (overlapBottom > 0 && overlapBottom < overlapTop);

        // Если один игрок явно сверху другого - делаем соскальзывание
        if (player1OnTop && !isGrounded1) {
            // Игрок 1 сверху - он соскальзывает вправо
            pos1.x += 2.0f; // Скорость соскальзывания
            pos2.x -= 1.0f; // Нижний игрок немного сдвигается
        }
        else if (player2OnTop && !isGrounded2) {
            // Игрок 2 сверху - он соскальзывает вправо  
            pos2.x += 2.0f; // Скорость соскальзывания
            pos1.x -= 1.0f; // Нижний игрок немного сдвигается
        }
        else {
            // Обычная коллизия - разрешаем по наименьшему перекрытию
            float minOverlapX = (fabsf(overlapLeft) < fabsf(overlapRight)) ? overlapLeft : overlapRight;
            float minOverlapY = (fabsf(overlapTop) < fabsf(overlapBottom)) ? overlapTop : overlapBottom;

            if (fabsf(minOverlapX) < fabsf(minOverlapY)) {
                // Разрешаем по X
                pos1.x -= minOverlapX * 0.5f;
                pos2.x += minOverlapX * 0.5f;
            }
            else {
                // Разрешаем по Y
                pos1.y += minOverlapY * 0.5f;
                pos2.y += minOverlapY * 0.5f;
            }
        }

        // Обновляем прямоугольники
        rect1.x = pos1.x;
        rect1.y = pos1.y;
        rect2.x = pos2.x;
        rect2.y = pos2.y;
    }

}