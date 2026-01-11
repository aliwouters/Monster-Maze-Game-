#ifndef ACTOR_H_
#define ACTOR_H_
//#include "Game.h"
#include <iostream>
#include <string>
#include <vector>
#include "utilities.h"
#include "GameObjects.h"

class Game;

class Actor {
public:
    Actor(int x, int y, int hp, int maxHP, Weapon* weapon, int armor, int strength, int dexterity, int sleepTime, std::string name, Game* game);
    virtual ~Actor();

    int getX() const;
    int getY() const;
    int getHP() const;
    int getMaxHP() const;
    Weapon* getWeapon() const;
    int getArmor() const;
    int getStrength() const;
    int getDexterity() const;
    int getSleepTime() const;
    std::string getName();

    void setX(int n_x);
    void setY(int n_y);
    void setHP(int n_hp);
    void setMaxHP(int n_maxHP);
    void setWeapon(Weapon* n_weapon);
    void setArmor(int n_armor);
    void setStrength(int n_strength);
    void setDexterity(int n_dexterity);
    void setSleepTime(int n_sleepTime);

protected:
    int m_x, m_y;
    int m_hp;
    int m_maxHP;
    Weapon* m_weapon;
    int m_armor;
    int m_strength;
    int m_dexterity;
    int m_sleepTime;
    std::string m_name;
    Game* m_game;
};

#endif // ACTOR_H_

