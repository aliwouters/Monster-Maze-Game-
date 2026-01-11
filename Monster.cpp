#include "Monster.h"
#include "Game.h"
#include "Player.h"
#include <string>
#include <cmath>
#include <algorithm>
#include <queue>
#include <climits>

Monster::Monster(int x, int y, std::string name, Game* game)
    : Actor(x, y, 20, 20, new ShortSword(0, 0, true), 2, 2, 2, 0, name, game)
{
    m_smellDistance = 0;
}


int Monster::getDist(int x1, int y1, int x2, int y2)
{
    return (abs(x2 - x1) + abs(y2 - y1));
}

void Monster::move()
{
    Player& player = m_game->getPlayer();
    std::vector<std::vector<char>>& board = m_game->getBoard();

    // Get player location AFTER THEY HAVE MOVED
    int playerX = player.getX();
    int playerY = player.getY();

    // TODO: Goblin doesn't see straight line, need to use BFS

    // Find distance to player BEFORE THEY HAVE MOVED
    int monsterX = getX();
    int monsterY = getY();
    int distToPlayer = getDist(monsterX, monsterY, playerX, playerY);

    // Find minimum distance and direction
    int minDist = distToPlayer;
    int minDir = -1; // UP=0, DOWN=1, LEFT=2, RIGHT=3
    // UP
    if (board[monsterY - 1][monsterX] != WALL && !(playerY == monsterY - 1 && playerX == monsterX) && board[monsterY - 1][monsterX] != 'B' && board[monsterY - 1][monsterX] != 'D' && board[monsterY - 1][monsterX] != 'S' && board[monsterY - 1][monsterX] != 'G')
    {
        int uDist = getDist(monsterX, monsterY - 1, playerX, playerY);
        if (uDist < minDist) {
            minDir = 0;
            minDist = uDist;
        }
    }
    // DOWN
    if (board[monsterY + 1][monsterX] != WALL && !(playerY == monsterY + 1 && playerX == monsterX) && board[monsterY + 1][monsterX] != 'B' && board[monsterY + 1][monsterX] != 'D' && board[monsterY + 1][monsterX] != 'S' && board[monsterY + 1][monsterX] != 'G')
    {
        int dDist = getDist(monsterX, monsterY + 1, playerX, playerY);
        if (dDist < minDist) {
            minDir = 1;
            minDist = dDist;
        }
    }
    // LEFT
    if (board[monsterY][monsterX - 1] != WALL && !(playerY == monsterY && playerX == monsterX - 1) && board[monsterY][monsterX - 1] != 'B' && board[monsterY][monsterX - 1] != 'D' && board[monsterY][monsterX - 1] != 'S' && board[monsterY][monsterX - 1] != 'G')
    {
        int lDist = getDist(monsterX - 1, monsterY, playerX, playerY);
        if (lDist < minDist) {
            minDir = 2;
            minDist = lDist;
        }
    }
    // RIGHT
    if (board[monsterY][monsterX + 1] != WALL && !(playerY == monsterY && playerX == monsterX + 1) && board[monsterY][monsterX + 1] != 'B' && board[monsterY][monsterX + 1] != 'D' && board[monsterY][monsterX + 1] != 'S' && board[monsterY][monsterX + 1] != 'G')
    {
        int rDist = getDist(monsterX + 1, monsterY, playerX, playerY);
        if (rDist < minDist) {
            minDir = 3;
            minDist = rDist;
        }
    }
    if (minDist + 1 <= m_smellDistance)
    {
        // Move monster
        switch (minDir) {
        case 0:
            setY(monsterY - 1);
            break;
        case 1:
            setY(monsterY + 1);
            break;
        case 2:
            setX(monsterX - 1);
            break;
        case 3:
            setX(monsterX + 1);
            break;
        default:
            // Doesn't move
            break;
        }
    }
}

void Monster::setPosition(int x, int y)
{
    m_x = x;
    m_y = y;
}

void Monster::attack()
{
    // attackerPoints = attackerDexterity + weaponDexterityBonus;
    // defenderPoints = defenderDexterity + defenderArmorPoints;
    // if (randInt(1, attackerPoints) >= randInt(1, defenderPoints))
    //     attacker has hit defender

    Player& player = m_game->getPlayer();

    int attackerPoints = m_dexterity + m_weapon->getDexterity();
    int defenderPoints = player.getDexterity() + player.getArmor();

    if (randInt(1, attackerPoints) >= randInt(1, defenderPoints)) {
        // monster has hit player
        int damage = m_weapon->getDamage();
        int playerHP = player.getHP();

        if (playerHP - damage > 0) {
            m_game->addActionLine("the " + m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at " + player.getName() + " and hits."); // TODO: Clause where it puts player to sleep
        }
        else {
            m_game->addActionLine("the " + m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at " + player.getName() + " dealing a final blow.");
            m_game->endGame('l');
        }

        player.setHP(playerHP - damage);

    }
    else {
        m_game->addActionLine("the " + m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at " + player.getName() + " and misses.");
    }
}

void Monster::dropItem()
{
    // Implement item drop logic
}

void Monster::setSmellDistance(int range)
{
    m_smellDistance = range;
}

void Monster::inflictDamage(int damage, std::vector<std::unique_ptr<Monster>>& monstersVec, std::vector<std::unique_ptr<gameObject>>& gameObjectsVec)
{
    if (m_hp - damage > 0) 
    {
        m_hp -= damage;
    }
    else 
    {
        // Monster has died
        std::cout << "need to kill of monster" << std::endl;
        bool standingOnItem = false;
        for (auto it = monstersVec.begin(); it != monstersVec.end(); ++it) {
            if (it->get() == this) 
            {
                
                for (auto iter = gameObjectsVec.begin(); iter != gameObjectsVec.end(); ++iter)
                {
                    if ((*iter)->getX() == this->getX() && (*iter)->getY() == this->getY())
                    {
                        standingOnItem = true;
                    }
                }
                //TODO: add check to ensure they are not already standing on an object
                if (!standingOnItem)
                {
                    if (dynamic_cast<Bogeyman*>(it->get()))  // 1/10 chance of dropping a magic axe
                    {
                        if (trueWithProbability(1/10))
                        {
                            gameObjectsVec.push_back(std::make_unique<MagicAxe>(this->getX(), this->getY(), "magic axe"));
                        }
                    }
                    else if (dynamic_cast<Snakewoman*>(it->get()))  // 1/3 chance of dropping a magic fang
                    {
                        if (trueWithProbability(1/3))
                        {
                            gameObjectsVec.push_back(std::make_unique<MagicFang>(this->getX(), this->getY(), "magic fang"));
                        }
                    }
                    else if (dynamic_cast<Dragon*>(it->get()))  // 100% chance of dropping a scroll
                    {
                        int pick = randInt(1, 5);
                        switch (pick)
                        {
                        case 1:
                            gameObjectsVec.push_back(std::make_unique<teleportationScroll>(this->getX(), this->getY()));
                            break;
                        case 2:
                            gameObjectsVec.push_back(std::make_unique<armorScroll>(this->getX(), this->getY()));
                            break;
                        case 3:
                            gameObjectsVec.push_back(std::make_unique<strengthScroll>(this->getX(), this->getY()));
                            break;
                        case 4:
                            gameObjectsVec.push_back(std::make_unique<healthScroll>(this->getX(), this->getY()));
                            break;
                        case 5:
                            gameObjectsVec.push_back(std::make_unique<dexterityScroll>(this->getX(), this->getY()));
                            break;
                        default:
                            break;
                        }
                    }
                    else if (dynamic_cast<Goblin*>(it->get())) // 1/3 chance of dropping magic fangs or magic axe
                    {
                        if (trueWithProbability(1 / 3))
                        {
                            int pick = randInt(1, 5);
                            switch (pick)
                            {
                            case 1:
                                gameObjectsVec.push_back(std::make_unique<MagicFang>(this->getX(), this->getY(), "magic fang"));
                                break;
                            case 2:
                                gameObjectsVec.push_back(std::make_unique<MagicAxe>(this->getX(), this->getY(), "magic axe"));
                                break;
                            default:
                                break;
                            }
                        }
                    }
                    std::cout << "kill off monster" << std::endl;
                    monstersVec.erase(it);
                    break;
                }
            }
        }
    }
}



int Monster::getSmellDistance()
{
    return m_smellDistance;
}

//////////////////////
// MARK: Monster Types
//////////////////////

Bogeyman::Bogeyman(int x, int y, Game* game)
    : Monster(x, y, "Bogeyman", game) {
    // Monster traits
    setHP(randInt(5, 10));
    ShortSword* weapon = new ShortSword(0, 0, true);
    setWeapon(weapon);
    setStrength(randInt(2, 3));
    setDexterity(randInt(2, 3));
    setArmor(2);
    setSmellDistance(5);
}

Snakewoman::Snakewoman(int x, int y, Game* game)
    : Monster(x, y, "Snakewoman", game)
{
    // Monster traits
    setHP(randInt(3, 6));
    MagicFang* weapon = new MagicFang(0, 0, true);
    setWeapon(weapon);
    setStrength(2);
    setDexterity(3);
    setArmor(3);
    setSmellDistance(3);
}

Dragon::Dragon(int x, int y, Game* game)
    : Monster(x, y, "Dragon", game)
{
    // Monster traits
    setHP(randInt(20, 25));
    LongSword* weapon = new LongSword(0, 0, true);
    setWeapon(weapon);
    setStrength(4);
    setDexterity(4);
    setArmor(4);
    setSmellDistance(0);
}

Goblin::Goblin(int x, int y, int smellDistance, Game* game)
    : Monster(x, y, "Goblin", game)
{
    // Monster traits
    setHP(randInt(15, 20));
    ShortSword* weapon = new ShortSword(0, 0, true);
    setWeapon(weapon);
    setStrength(3);
    setDexterity(1);
    setArmor(1);
    setSmellDistance(smellDistance);
}

// Override move method for Goblin

// Recursive function for BFS
// bool bfs(std::vector<std::vector<char>>& board, int x, int y, int playerX, int playerY, int smellDistance, int steps, std::vector<std::vector<bool>>& visited, int& resultDirection, bool& foundPlayer) {
//     // Don't search beyond limit
//     if (steps > smellDistance) 
//         return false;
//     // If we've found player, end the rest
//     if (foundPlayer)
//         return true;
//     // Invalid tile
//     if (x < 0 || x > WIDTH - 1 || y < 0 || y > HEIGHT - 1 || visited[y][x] || board[y][x] == WALL) 
//         return false;

//     std::cout << "Visited tile at x: " << x << " y: " << y << std::endl;

//     visited[y][x] = true;

//     // Found the player
//     if (x == playerX && y == playerY) {
//         std::cout << "found player in direction: " << resultDirection << std::endl;
//         foundPlayer = true;
//         return true;
//     }

//     // Movements vector
//     std::vector<std::tuple<int, int, int>> directions = {
//         {x, y - 1, 0}, // newX, newY, dir
//         {x, y + 1, 1}, 
//         {x - 1, y, 2}, 
//         {x + 1, y, 3}
//     };

//     for (const auto& [newX, newY, dir] : directions) {
//         if (bfs(board, newX, newY, playerX, playerY, smellDistance, steps + 1, visited, resultDirection, foundPlayer)) {
//             if (steps == 0) {
//                 std::cout << "Set direction to: " << dir << std::endl;
//                 resultDirection = dir;
//             }
//             return true;
//         }
//     }

//     return false;
// }

int heuristic(int x1, int y1, int x2, int y2)
{
    return (abs(x2 - x1) + abs(y2 - y1));
}

// Recursive A* function
bool aStarRecursive(std::vector<std::vector<char>>& board, std::vector<std::tuple<int, int, int, int, int>>& openList, std::vector<std::vector<bool>>& visited, int playerX, int playerY, int smellDistance, int& resultDirection) {
    if (openList.empty()) return false;

    // Sort open list by priority
    std::sort(openList.begin(), openList.end(), [](const auto& a, const auto& b) {
        return std::get<4>(a) > std::get<4>(b); // Sort by priority
    });

    auto [currentX, currentY, currentSteps, firstDirection, currentPriority] = openList.back();
    openList.pop_back();

    if (heuristic(currentX, currentY, playerX, playerY) > smellDistance || currentSteps > smellDistance) return false; 

    if (currentX == playerX && currentY == playerY) {
        resultDirection = firstDirection;
        return true;
    }

    // Directions
    std::vector<std::tuple<int, int, int>> directions = {
        {currentX, currentY - 1, 0}, 
        {currentX, currentY + 1, 1}, 
        {currentX - 1, currentY, 2}, 
        {currentX + 1, currentY, 3}
    };

    for (const auto& [newX, newY, dir] : directions) {
        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 && !visited[newY][newX] &&
            board[newY][newX] != WALL &&
            board[newY][newX] != 'B' &&
            board[newY][newX] != 'D' &&
            board[newY][newX] != 'S' &&
            board[newY][newX] != 'G' ) {

            visited[newY][newX] = true;
            int newSteps = currentSteps + 1;
            int priority = newSteps + heuristic(newX, newY, playerX, playerY);
            openList.push_back({newX, newY, newSteps, currentSteps == 0 ? dir : firstDirection, priority});
        }
    }

    return aStarRecursive(board, openList, visited, playerX, playerY, smellDistance, resultDirection);
}

void Goblin::move()
{
    Player& player = m_game->getPlayer();
    std::vector<std::vector<char>>& board = m_game->getBoard();

    // Get player location AFTER THEY HAVE MOVED
    int playerX = player.getX();
    int playerY = player.getY();

    // Find distance to player BEFORE THEY HAVE MOVED
    int monsterX = getX();
    int monsterY = getY();

    std::cout << "Goblin at x: " << monsterX << " y: " << monsterY << std::endl;

    int distToPlayer = getDist(monsterX, monsterY, playerX, playerY);

    // Only call BFS algorithm if there is a chance the Goblin can smell player
    std::vector<std::tuple<int, int, int, int, int>> openList; // (x, y, steps, firstDirection, priority)
    std::vector<std::vector<bool>> visited(board.size(), std::vector<bool>(board[0].size(), false));

    visited[monsterY][monsterX] = true;

    openList.push_back({monsterX, monsterY, 0, -1, heuristic(monsterX, monsterY, playerX, playerY)});

    int resultDirection = -1;

    if (aStarRecursive(board, openList, visited, playerX, playerY, m_smellDistance, resultDirection)) {
        // Player found in range
        switch (resultDirection) {
            case 0:
                setY(monsterY - 1);
                break;
            case 1:
                setY(monsterY + 1);
                break;
            case 2:
                setX(monsterX - 1);
                break;
            case 3:
                setX(monsterX + 1);
                break;
            default:
                // Doesn't move
                break;
        }
    } 
}
