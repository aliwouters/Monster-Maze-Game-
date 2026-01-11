#ifndef MONSTER_H_
#define MONSTER_H_
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "Actor.h"

class Player;

class Monster : public Actor {
public:
    Monster(int x, int y, std::string name, Game* game);
    virtual ~Monster() = default; // Make destructor virtual

    virtual void move();
    void setPosition(int x, int y);
    void attack();
    void dropItem();
    void setSmellDistance(int range);
    void inflictDamage(int damage, std::vector<std::unique_ptr<Monster>>& monstersVec, std::vector<std::unique_ptr<gameObject>>& gameObjectsVec);
    int getSmellDistance();
    int getDist(int x1, int y1, int x2, int y2);

protected:
    int m_smellDistance;
};

class Bogeyman : public Monster {
public:
    Bogeyman(int x, int y, Game* game);
    virtual ~Bogeyman() = default; // Make destructor virtual

private:
};

class Snakewoman : public Monster {
public:
    Snakewoman(int x, int y, Game* game);
    virtual ~Snakewoman() = default; // Make destructor virtual

private:
};

class Dragon : public Monster {
public:
    Dragon(int x, int y, Game* game);
    virtual ~Dragon() = default; // Make destructor virtual

private:
};

class Goblin : public Monster {
public:
    Goblin(int x, int y, int smellDistance, Game* game);
    virtual void move();
    virtual ~Goblin() = default; // Make destructor virtual

private:
};

#endif // MONSTER_H_