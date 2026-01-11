#ifndef PLAYER_H_
#define PLAYER_H_
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "Actor.h"

class Monster;

class Player : public Actor {
public:
    Player(int x, int y, Game* game);

    bool hasGoldenIdol() const;
    void increaseArmor(int amount);
    void increaseStrength(int amount);
    void increaseMaxHP(int amount);
    void increaseDexterity(int amount);
    void setPosition(int x, int y);
    void inflictDamage(int damage);

    void move(int dir);
    void attack(int x, int y);

    void setSymbol(std::vector<std::vector<char>>& board);
    void getPosition();
private:
    bool onWeapon;
    bool onScroll;
    bool onStairs;
    int maxHP;
};

#endif // PLAYER_H_