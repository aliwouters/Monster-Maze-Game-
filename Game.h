#ifndef GAME_INCLUDED
#define GAME_INCLUDED

#include <vector>
#include <memory>
#include "Actor.h"
#include "Monster.h"
#include "Player.h"
#include "GameObjects.h"


const int WIDTH = 70;
const int HEIGHT = 18;
const char WALL = '#';
const char STAIRCASE = '>';
const char GOLDENIDOL = '&';
const char ROOM = ' ';
const char PLAYER = '@';


class Game
{
public:
    Game(int goblinSmellDistance);
    void play();
    void generateBoard();
    int getLevel() const;
    void newLevel();
    void renderBoard();
    void display();
    void endGame(char state);

    Player& getPlayer();
    std::vector<std::vector<char>>& getBoard();
    std::vector<std::unique_ptr<Monster>>& getMonstersVec();
    std::vector<std::unique_ptr<gameObject>>& getGameObjectsVec();
    std::vector<std::unique_ptr<gameObject>>& getInventory();

    void addActionLine(std::string line);

    // Player Turn
    bool playerTurn(char input);
    bool grab();
    void displayInventory();
    bool descend();
    bool quit();
    bool cheat(); 

    // Monster Turn
    void monstersTurn();

protected:
    std::vector<std::vector<char>> stationaryBoard; // Stuff that stays constant
    std::vector<std::vector<char>> board; // Realtime picture of the board
    std::vector<std::unique_ptr<Monster>> monstersVec; // Container to store monster objects
    std::vector<std::unique_ptr<gameObject>> gameObjectsVec; // Container to store game objects
    std::vector<std::unique_ptr<gameObject>> inventory; // items held by the player

private:
    std::string m_actionLines;
    int level;
    int m_goblinSmellDistance;
    Player player;
    bool gameOver;
};

#endif // GAME_INCLUDED
