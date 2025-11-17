#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"

namespace Collision {
    bool CheckRectRect(const Rectangle& rect1, const Rectangle& rect2);
    bool CheckAttackHit(const Rectangle& attacker, const Rectangle& defender, bool attackerFacingRight);
    Vector2 CalculateKnockback(const Rectangle& attacker, const Rectangle& defender, float force);
    void ResolveCollision(Rectangle& rect1, Rectangle& rect2, Vector2& vel1, Vector2& vel2);
    bool IsBackAttack(const Rectangle& attacker, const Rectangle& defender, bool defenderFacingRight);
    void PreventOverlap(Rectangle& rect1, Rectangle& rect2, Vector2& pos1, Vector2& pos2, bool& isGrounded1, bool& isGrounded2);
};

#endif