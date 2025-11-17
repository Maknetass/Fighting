#include "Player.h"
#include <cmath>

Player::Player(int gamepad, bool startFacingRight)
    : Character(WARRIOR, "Warrior", RED), gamepadId(gamepad), facingRight(startFacingRight) {
    position = { 400, 700 };
    velocity = { 0, 0 };
    state = IDLE;
    stateTimer = 0;
    isBlocking = false;
    isInvulnerable = false;
    invulnerabilityTimer = 0;
    isGrounded = true;
    UpdateHitbox();
}

void Player::Update() {

    if (isInvulnerable) {
        invulnerabilityTimer -= GetFrameTime();
        if (invulnerabilityTimer <= 0) isInvulnerable = false;
    }

    HandleInput();

    UpdateState();

    if (!isGrounded) ApplyGravity();

    position.x += velocity.x;
    position.y += velocity.y;

    // Границы для фуллскрина
    if (position.x < 100) position.x = 100;
    if (position.x > 1820) position.x = 1820;
    if (position.y > 700) {
        position.y = 700;
        velocity.y = 0;
        isGrounded = true;
        if (state == JUMPING) state = IDLE;
    }

    UpdateHitbox();

    if (stateTimer > 0) {
        stateTimer -= GetFrameTime();
        if (stateTimer <= 0) {
            if (state == HURT || state == PUNCHING || state == KICKING) state = IDLE;
        }
    }
}

void Player::Draw() {
    Color drawColor = color;
    if (isInvulnerable && (int)(invulnerabilityTimer * 10) % 2 == 0) drawColor = ColorAlpha(color, 0.5f);
    if (isBlocking) drawColor = ColorAlpha(color, 0.7f);

    // Большой прямоугольник для персонажа
    DrawRectangleRec(hitbox, drawColor);

    // Цветные стрелки над персонажами
    if (gamepadId == 0) {
        // Красная стрелка для игрока 1
        float arrowX = hitbox.x + hitbox.width / 2;
        float arrowY = hitbox.y - 30;

        DrawTriangle(
            { arrowX, arrowY },
            { arrowX - 15, arrowY - 20 },
            { arrowX + 15, arrowY - 20 },
            RED
        );
        // Подпись "PLAYER 1"
        DrawText("PLAYER 1", hitbox.x - 20, hitbox.y - 70, 20, RED);
    }
    else {
        // Синяя стрелка для игрока 2
        float arrowX = hitbox.x + hitbox.width / 2;
        float arrowY = hitbox.y - 30;

        DrawTriangle(
            { arrowX, arrowY },
            { arrowX - 15, arrowY - 20 },
            { arrowX + 15, arrowY - 20 },
            BLUE
        );
        // Подпись "PLAYER 2"
        DrawText("PLAYER 2", hitbox.x - 20, hitbox.y - 70, 20, BLUE);
    }

    // Стрелка направления (куда смотрит персонаж)
    float directionX = facingRight ? hitbox.x + hitbox.width + 15 : hitbox.x - 15;
    DrawTriangle(
        { directionX, hitbox.y + hitbox.height / 2 },
        { directionX + (facingRight ? -10 : 10), hitbox.y + hitbox.height / 2 - 10 },
        { directionX + (facingRight ? -10 : 10), hitbox.y + hitbox.height / 2 + 10 },
        WHITE
    );

    // ВИЗУАЛИЗАЦИЯ АТАК - КВАДРАТЫ ДЛЯ РУК И НОГ
    if (state == PUNCHING) {
        // КВАДРАТ ДЛЯ РУКИ (сверху)
        Rectangle punchHitbox = GetAttackHitbox();
        DrawRectangleRec(punchHitbox, ColorAlpha(YELLOW, 0.7f));
        DrawRectangleLinesEx(punchHitbox, 3, ORANGE);
        DrawText("PUNCH!", punchHitbox.x, punchHitbox.y - 20, 15, ORANGE);
    }

    if (state == KICKING) {
        // КВАДРАТ ДЛЯ НОГИ (снизу) - БОЛЬШОЙ
        Rectangle kickHitbox = GetAttackHitbox();
        DrawRectangleRec(kickHitbox, ColorAlpha(RED, 0.7f));
        DrawRectangleLinesEx(kickHitbox, 3, MAROON);
        DrawText("KICK!", kickHitbox.x, kickHitbox.y - 20, 15, MAROON);
    }

    // Индикатор прыжка
    if (!isGrounded) {
        DrawCircle(hitbox.x + hitbox.width / 2, hitbox.y - 15, 8, YELLOW);
    }

    // Индикатор блока
    if (isBlocking) {
        DrawCircle(hitbox.x + hitbox.width / 2, hitbox.y - 60, 6, GREEN);
    }
}

void Player::HandleInput() {
    if (state == HURT) return;

    float moveX = 0;

    // Управление для игрока 1 (клавиатура)
    if (gamepadId == 0) {
        if (IsKeyDown(KEY_A)) moveX = -1;
        if (IsKeyDown(KEY_D)) moveX = 1;

        // Прыжок - Space
        if (IsKeyPressed(KEY_SPACE)) {
            Jump();
        }

        // Атаки - F (удар), G (пинок) - ПРОСТЫЕ КЛАВИШИ
        if (IsKeyPressed(KEY_F)) {
            Punch();
        }
        if (IsKeyPressed(KEY_G)) {
            Kick();
        }

        // Блок - H (удерживать)
        Block(IsKeyDown(KEY_H));
    }

    // Управление для игрока 2 (клавиатура - дополнительные клавиши)
    if (gamepadId == 1) {
        if (IsKeyDown(KEY_LEFT)) moveX = -1;
        if (IsKeyDown(KEY_RIGHT)) moveX = 1;

        // Прыжок - Right Control
        if (IsKeyPressed(KEY_RIGHT_CONTROL)) {
            Jump();
        }

        // Атаки - NUM1 (удар), NUM2 (пинок)
        if (IsKeyPressed(KEY_ONE)) {
            Punch();
        }
        if (IsKeyPressed(KEY_TWO)) {
            Kick();
        }

        // Блок - NUM3 (удерживать)
        Block(IsKeyDown(KEY_THREE));
    }

    // Обновление направления
    if (std::fabs(moveX) > 0.1f) {
        facingRight = moveX > 0;
    }

    // Применение движения
    float moveSpeed = isGrounded ? speed : speed * 0.7f;
    velocity.x = moveX * moveSpeed;
}

void Player::Punch() {
    if (state == IDLE || state == WALKING || state == BLOCKING) {
        state = PUNCHING;
        stateTimer = 0.3f;
        printf("PLAYER %d PUNCH!\n", gamepadId + 1);
    }
}

void Player::Kick() {
    if (state == IDLE || state == WALKING || state == BLOCKING) {
        state = KICKING;
        stateTimer = 0.4f;
        printf("PLAYER %d KICK!\n", gamepadId + 1);
    }
}

void Player::Jump() {
    if (isGrounded) {
        velocity.y = -18.0f;
        isGrounded = false;
        state = JUMPING;
        printf("PLAYER %d JUMP!\n", gamepadId + 1);
    }
}

void Player::Block(bool blocking) {
    isBlocking = blocking;
    if (isBlocking && (state == IDLE || state == WALKING) && isGrounded) {
        state = BLOCKING;
    }
}

void Player::ApplyGravity() {
    velocity.y += 0.8f;
    if (velocity.y > 20.0f) velocity.y = 20.0f;
}

Rectangle Player::GetAttackHitbox() const {
    if (!IsAttacking()) return { 0, 0, 0, 0 };

    if (state == PUNCHING) {
        // КВАДРАТ ДЛЯ РУКИ (сверху) - меньше
        float attackWidth = 60, attackHeight = 40;
        float attackX = facingRight ? hitbox.x + hitbox.width : hitbox.x - attackWidth;
        float attackY = hitbox.y + 20; // Выше - РУКА
        return { attackX, attackY, attackWidth, attackHeight };
    }
    else if (state == KICKING) {
        // КВАДРАТ ДЛЯ НОГИ (снизу) - БОЛЬШЕ
        float attackWidth = 80, attackHeight = 50;
        float attackX = facingRight ? hitbox.x + hitbox.width : hitbox.x - attackWidth;
        float attackY = hitbox.y + hitbox.height - 30; // Ниже - НОГА
        return { attackX, attackY, attackWidth, attackHeight };
    }

    return { 0, 0, 0, 0 };
}

float Player::GetAttackDamage() const {
    if (state == PUNCHING) return punchDamage;
    if (state == KICKING) return kickDamage;
    return 0;
}

void Player::TakeDamage(float damage, bool fromBehind) {
    if (isInvulnerable) return;
    if (damage < 0) {
        health -= damage;
        if (health > maxHealth) health = maxHealth;
        return;
    }
    if (isBlocking) damage *= 0.4f;
    if (fromBehind) damage *= 1.25f;
    health -= damage;
    if (health < 0) health = 0;
    isInvulnerable = true;
    invulnerabilityTimer = 1.0f;
    state = HURT;
    stateTimer = 0.3f;
}

void Player::ApplyKnockback(Vector2 knockback) {
    velocity.x = knockback.x;
    velocity.y = knockback.y;
    isGrounded = false;
    state = HURT;
    stateTimer = 0.3f;
}

void Player::HandleCollision(const Rectangle& otherHitbox) {
    Rectangle myHitbox = GetHitbox();
    if (!CheckCollisionRecs(myHitbox, otherHitbox)) return;

    float overlapLeft = (myHitbox.x + myHitbox.width) - otherHitbox.x;
    float overlapRight = (otherHitbox.x + otherHitbox.width) - myHitbox.x;
    float overlapTop = (myHitbox.y + myHitbox.height) - otherHitbox.y;
    float overlapBottom = (otherHitbox.y + otherHitbox.height) - myHitbox.y;

    float minOverlap = fminf(fminf(fabsf(overlapLeft), fabsf(overlapRight)),
        fminf(fabsf(overlapTop), fabsf(overlapBottom)));

    if (fabsf(overlapLeft) == minOverlap) {
        position.x -= overlapLeft;
    }
    else if (fabsf(overlapRight) == minOverlap) {
        position.x += overlapRight;
    }
    else if (fabsf(overlapTop) == minOverlap) {
        position.y -= overlapTop;
        if (velocity.y < 0) velocity.y = 0;
    }
    else if (fabsf(overlapBottom) == minOverlap) {
        position.y += overlapBottom;
        if (!isGrounded) {
            isGrounded = true;
            velocity.y = 0;
        }
    }

    UpdateHitbox();
}

void Player::UpdateHitbox() {
    hitbox = { position.x - 25, position.y - 50, 50, 100 };
}

void Player::UpdateState() {
    if (state == HURT || state == JUMPING || state == PUNCHING || state == KICKING) return;
    if (isBlocking) state = BLOCKING;
    else if (std::fabs(velocity.x) > 0.1f && isGrounded) state = WALKING;
    else state = IDLE;
}

void Player::Reset() {
    Character::Reset();
    state = IDLE;
    stateTimer = 0;
    isBlocking = false;
    isInvulnerable = false;
    invulnerabilityTimer = 0;
    isGrounded = true;
    velocity = { 0, 0 };
}

void Player::SetPosition(float x, float y) {
    position = { x, y };
    UpdateHitbox();
}