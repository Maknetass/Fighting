#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include "raylib.h"

enum PlayerState {
    IDLE,
    WALKING,
    PUNCHING,
    KICKING,
    BLOCKING,
    HURT,
    JUMPING
};

class Player : public Character {
private:
    int gamepadId;
    bool facingRight;
    Vector2 position;
    Vector2 velocity;
    PlayerState state;
    float stateTimer;
    bool isBlocking;
    bool isInvulnerable;
    float invulnerabilityTimer;
    bool isGrounded;
    Rectangle hitbox;

public:
    Player(int gamepad = 0, bool startFacingRight = true);

    void Update();
    void Draw();
    void Reset();

    void HandleInput();
    void Punch();
    void Kick();
    void Block(bool blocking);
    void Jump();

    Rectangle GetHitbox() const { return hitbox; }
    Rectangle GetAttackHitbox() const;
    bool IsAttacking() const { return state == PUNCHING || state == KICKING; }
    bool IsFacingRight() const { return facingRight; }
    bool IsKicking() const { return state == KICKING; }
    bool IsInvulnerable() const { return isInvulnerable; }
    float GetAttackDamage() const;

    void TakeDamage(float damage, bool fromBehind);
    void ApplyKnockback(Vector2 knockback);
    void HandleCollision(const Rectangle& otherHitbox);
    void ApplyGravity();

    void SetPosition(float x, float y);
    Vector2 GetPosition() const { return position; }

private:
    void UpdateHitbox();
    void UpdateState();
};

#endif