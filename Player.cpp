#include "Player.h"
#include "Game.h"
#include "Monster.h"

Player::Player(int x, int y, Game* game)
    : Actor(x, y, 20, 20, new ShortSword(0, 0, true), 2, 2, 2, 0, "Player", game) {

    // Add short sword to inventory
    std::vector<std::unique_ptr<gameObject>>& inventory = game->getInventory();
    inventory.push_back(std::make_unique<ShortSword>(x, y, false));
}

bool Player::hasGoldenIdol() const {
    // Implementation goes here
    return false;
}

void Player::increaseArmor(int amount) {
    m_armor += amount;
}

void Player::increaseStrength(int amount) {
    m_strength += amount;
}

void Player::increaseMaxHP(int amount) {
    m_maxHP += amount;
}

void Player::increaseDexterity(int amount) {
    m_dexterity += amount;
}

void Player::setPosition(int x, int y) {
    m_x = x;
    m_y = y;
}

void Player::inflictDamage(int damage)
{
    if (m_hp - damage > 0) {
        m_hp -= damage;
    }
    else {
        // Player has died
        // TODO: Implement game over behaviour
        std::cout << "Player dead" << std::endl;
    }
}

bool getMonsterAtCoords(int x, int y, std::vector<std::unique_ptr<Monster>>& monstersVec, Monster*& monster)
{
    for (auto it = monstersVec.begin(); it != monstersVec.end(); ++it) {
        int monsterX = (*it)->getX();
        int monsterY = (*it)->getY();

        if (x == monsterX && y == monsterY) {
            monster = it->get();
            return true;
        }
    }
    return false;
}

void Player::move(int dir)
{
    std::vector<std::vector<char>>& board = m_game->getBoard();

    switch (dir)
    {
    case 0: // UP
        if (board[m_y - 1][m_x] == ROOM || board[m_y - 1][m_x] == ')' || board[m_y - 1][m_x] == '?' || board[m_y - 1][m_x] == '>' || board[m_y - 1][m_x] == '&')
        {
            m_y--;
        }
        else if (board[m_y - 1][m_x] == 'B' || board[m_y - 1][m_x] == 'D' || board[m_y - 1][m_x] == 'G' || board[m_y - 1][m_x] == 'S')
        {
            attack(m_x, m_y - 1);
        }
        break;

    case 1: // DOWN
        if (board[m_y + 1][m_x] == ROOM || board[m_y + 1][m_x] == ')' || board[m_y + 1][m_x] == '?' || board[m_y + 1][m_x] == '>' || board[m_y + 1][m_x] == '&')
        {
            m_y++;
        }
        else if (board[m_y + 1][m_x] == 'B' || board[m_y + 1][m_x] == 'D' || board[m_y + 1][m_x] == 'G' || board[m_y + 1][m_x] == 'S')
        {
            attack(m_x, m_y + 1);
        }
        break;

    case 2: // LEFT
        if (board[m_y][m_x - 1] == ROOM || board[m_y][m_x - 1] == ')' || board[m_y][m_x - 1] == '?' || board[m_y][m_x - 1] == '>' || board[m_y][m_x - 1] == '&')
        {
            m_x--;
        }
        else if (board[m_y][m_x - 1] == 'B' || board[m_y][m_x - 1] == 'D' || board[m_y][m_x - 1] == 'G' || board[m_y][m_x - 1] == 'S')
        {
            attack(m_x - 1, m_y);
        }
        break;

    case 3: // RIGHT
        if (board[m_y][m_x + 1] == ROOM || board[m_y][m_x + 1] == ')' || board[m_y][m_x + 1] == '?' || board[m_y][m_x + 1] == '>' || board[m_y][m_x + 1] == '&')
        {
            m_x++;
        }
        else if (board[m_y][m_x + 1] == 'B' || board[m_y][m_x + 1] == 'D' || board[m_y][m_x + 1] == 'G' || board[m_y][m_x + 1] == 'S')
        {
            attack(m_x + 1, m_y);
        }
        break;
    default:
        break;
    }
}

void Player::attack(int x, int y) {
    // attackerPoints = attackerDexterity + weaponDexterityBonus;
    // defenderPoints = defenderDexterity + defenderArmorPoints;
    // if (randInt(1, attackerPoints) >= randInt(1, defenderPoints))
    //     attacker has hit defender
    std::vector<std::unique_ptr<Monster>>& monstersVec = m_game->getMonstersVec();
    std::vector<std::unique_ptr<gameObject>>& gameObjectsVec = m_game->getGameObjectsVec();

    Monster* monster = nullptr;
    if (!getMonsterAtCoords(x, y, monstersVec, monster))
        return;

    int attackerPoints = m_dexterity + m_weapon->getDexterity();
    int defenderPoints = monster->getDexterity() + monster->getArmor();

    if (randInt(1, attackerPoints) >= randInt(1, defenderPoints)) {
        // player has hit monster
        int damage = m_weapon->getDamage();

        if (monster->getHP() - damage > 0) {
            m_game->addActionLine(m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at the " + monster->getName() + " and hits."); // TODO: Clause where it puts monster to sleep
        }
        else {
            m_game->addActionLine(m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at the " + monster->getName() + " dealing a final blow.");
        }

        monster->inflictDamage(damage, monstersVec, gameObjectsVec);

    }
    else {
        m_game->addActionLine(m_name + ' ' + m_weapon->getAction() + ' ' + m_weapon->getName() + " at the " + monster->getName() + " and misses.");
    }
}
