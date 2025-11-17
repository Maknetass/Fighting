#include "Character.h"
#include <cmath>

Character::Character(CharacterType charType, const std::string& charName, Color charColor) {
    type = charType;
    name = charName;
    color = charColor;
    maxHealth = 200.0f;  // сбекхвхк дн 200 HP
    health = maxHealth;
    speed = 3.5f;
    punchDamage = 8.0f;
    kickDamage = 12.0f;
    knockbackForce = 10.0f;
}

void Character::TakeDamage(float damage, bool fromBehind) {
    if (fromBehind) damage *= 1.25f;
    health -= damage;
    if (health < 0) health = 0;
}

void Character::Reset() {
    health = maxHealth;
}