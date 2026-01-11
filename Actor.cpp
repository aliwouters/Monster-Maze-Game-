#include "Actor.h"
#include "Game.h"
#include <iostream>

using namespace std;

Actor::Actor(int x, int y, int hp, int maxHP, Weapon* weapon, int armor, int strength, int dexterity, int sleepTime, std::string name, Game* game)
    : m_x(x), m_y(y), m_hp(hp), m_maxHP(maxHP), m_weapon(weapon), m_armor(armor), m_strength(strength), m_dexterity(dexterity), m_sleepTime(sleepTime), m_name(name), m_game(game) {}

Actor::~Actor() {}

int Actor::getX() const {
    return m_x;
}

int Actor::getY() const {
    return m_y;
}

int Actor::getHP() const {
    return m_hp;
}

int Actor::getMaxHP() const {
    return m_maxHP;
}

Weapon* Actor::getWeapon() const {
    return m_weapon;
}

int Actor::getArmor() const {
    return m_armor;
}

int Actor::getStrength() const {
    return m_strength;
}

int Actor::getDexterity() const {
    return m_dexterity;
}

int Actor::getSleepTime() const {
    return m_sleepTime;
}

std::string Actor::getName()
{
    return m_name;
}

void Actor::setX(int n_x) {
    if (n_x < 70)
    {
        m_x = n_x;
    }
}

void Actor::setY(int n_y) {
    if (n_y < 18)
    {
        m_y = n_y;

    }
}

void Actor::setHP(int n_hp) {
    if (n_hp >= 0 && n_hp <= m_maxHP)
    {
        m_hp = n_hp;
    }
    else {
        std::cout << "Actor has died" << std::endl;
    }
}

void Actor::setMaxHP(int n_maxHP) {
    if (n_maxHP >= 0 && n_maxHP < 100)
    {
        m_maxHP = n_maxHP;

    }
}

void Actor::setWeapon(Weapon* n_weapon) {
    m_weapon = n_weapon;
}

void Actor::setArmor(int n_armor) {
    if (n_armor >= 0 && n_armor < 100)
    {
        m_armor = n_armor;

    }
}

void Actor::setStrength(int n_strength) {
    if (n_strength >= 0 && n_strength < 100)
    {
        m_strength = n_strength;
    }
}

void Actor::setDexterity(int n_dexterity) {
    if (n_dexterity >= 0 && n_dexterity < 100)
    {
        m_dexterity = n_dexterity;

    }
}

void Actor::setSleepTime(int n_sleepTime) {
    if (n_sleepTime >= 0 && n_sleepTime < 10)
    {
        m_sleepTime = n_sleepTime;

    }
}


