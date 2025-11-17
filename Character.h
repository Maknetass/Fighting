#ifndef CHARACTER_H
#define CHARACTER_H

#include "raylib.h"
#include <string>

enum CharacterType {
    WARRIOR,
    NINJA,
    MAGE,
    BOXER
};

class Character {
protected:
    CharacterType type;
    std::string name;
    float health;
    float maxHealth;
    float speed;
    float punchDamage;
    float kickDamage;
    float knockbackForce;
    Color color;

public:
    Character()=default;
    Character(CharacterType type, const std::string& name, Color color);
    virtual ~Character() = default;

    float GetHealth() const { return health; }
    float GetMaxHealth() const { return maxHealth; }
    float GetPunchDamage() const { return punchDamage; }
    float GetKickDamage() const { return kickDamage; }
    float GetKnockbackForce() const { return knockbackForce; }
    float GetSpeed() const { return speed; }
    Color GetColor() const { return color; }
    std::string GetName() const { return name; }

    virtual void TakeDamage(float damage, bool fromBehind);
    void Reset();
};

#endif