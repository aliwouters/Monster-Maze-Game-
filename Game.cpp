#include "Game.h"
#include "utilities.h"
#include <iostream>
using namespace std;

void Game::play()
{
    while (getLevel() <= 4)
    {
        generateBoard();
        renderBoard();
        display();
        char prevInput;
        char input = 'M';
        while (gameOver == false)
        {
            prevInput = input;
            input = getCharacter();

            // TODO: Switch statement that if not valid input, continue;

            // Player Turn
            playerTurn(input);

            // Monsters Turn
            monstersTurn();

            renderBoard();

            // No display logic here, just weapon/scroll changing
            char base = 'a';
            int index = input - base;
            switch (prevInput) {
                case 'w':
                {  
                    // Look at current input to change weapon
                    if (index >= 0 && index <= inventory.size() - 1) {
                        gameObject* obj = inventory[index].get();
                        Weapon* weapon = dynamic_cast<Weapon*>(obj);
                        if (weapon) {
                            addActionLine("You are weilding a " + weapon->getName() + ".");
                        } else {
                            addActionLine("You can't weild " + obj->getName() + ".");
                        }
                    }
                    break;
                }
                case 'r':
                {
                    // Look at current input to read and dispose of scroll
                    if (index >= 0 && index <= inventory.size() - 1) {
                        gameObject* obj = inventory[index].get();
                        Scroll* scroll = dynamic_cast<Scroll*>(obj);
                        if (scroll) {
                            addActionLine("You read the scroll called " + scroll->getName() + ".");
                            scroll->scrollAction(this);

                            inventory.erase(inventory.begin() + index);
                        } else {
                            addActionLine("You can't read a " + obj->getName() + ".");
                        }
                    }
                    break;
                }
                default:
                    break;
            }


            switch (input) {
                case 'w':
                case 'r':
                case 'i':
                    displayInventory();
                    break;
                default:
                    display();
                    break;
            }

        }
        break;
    }
}

Game::Game(int goblinSmellDistance)
    : player(1, 1, this), // Initialize player position
    m_goblinSmellDistance(goblinSmellDistance)
{
    level = 0;
    gameOver = false;

}

void createCorridor(std::vector<std::vector<char>>& stationaryBoard, int x1, int y1, int x2, int y2) {
    int x = x1;
    int y = y1;

    while (x != x2) {
        stationaryBoard[y][x] = ' ';
        x += (x2 > x1) ? 1 : -1;
    }

    while (y != y2) {
        stationaryBoard[y][x] = ' ';
        y += (y2 > y1) ? 1 : -1;
    }
}

void createRoom(std::vector<std::vector<char>>& stationaryBoard, int x, int y, int roomWidth, int roomHeight) {
    for (int i = y; i < y + roomHeight; i++) {
        for (int j = x; j < x + roomWidth; j++) {
            if (i > 0 && i < HEIGHT - 1 && j > 0 && j < WIDTH - 1) {
                stationaryBoard[i][j] = ' ';
            }
        }
    }
}

bool isRoomPlacementValid(const std::vector<std::vector<char>>& stationaryBoard, int x, int y, int roomWidth, int roomHeight) {
    for (int i = y - 1; i < y + roomHeight + 1; i++) {
        for (int j = x - 1; j < x + roomWidth + 1; j++) {
            if (stationaryBoard[i][j] != '#') {
                return false;
            }
        }
    }
    return true;
}

void generateLayout(std::vector<std::vector<char>>& stationaryBoard)
{
    stationaryBoard = std::vector<std::vector<char>>(HEIGHT, std::vector<char>(WIDTH, '#'));

    int numRooms = 5;
    int MAX_ATTEMPTS = 500;
    std::vector<std::pair<int, int>> roomCenters;

    // Create rooms
    for (int i = 0; i < numRooms; i++) {
        bool roomPlaced = false;
        for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
            int roomWidth = 4 + randInt(1, 6);
            int roomHeight = 4 + randInt(1, 4);
            int x = 1 + randInt(1, WIDTH - roomWidth - 2);
            int y = 1 + randInt(1, HEIGHT - roomHeight - 2);

            if (isRoomPlacementValid(stationaryBoard, x, y, roomWidth, roomHeight)) {
                createRoom(stationaryBoard, x, y, roomWidth, roomHeight);
                roomCenters.push_back({ x + roomWidth / 2, y + roomHeight / 2 });
                roomPlaced = true;
                break;
            }
        }

        if (!roomPlaced) {
            // Failed to place room after MAX_ATTEMPTS
        }
    }

    // Connect rooms with corridors
    for (size_t i = 1; i < roomCenters.size(); ++i) {
        createCorridor(stationaryBoard, roomCenters[i - 1].first, roomCenters[i - 1].second, roomCenters[i].first, roomCenters[i].second);
    }
}

void Game::generateBoard()
{
    // OVERVIEW: Places stationary non-class elements on board, 
    // sets x, y coordinates of all other class elements
    int x = 0;
    int y = 0;
    int s = 0;

    //TODO: decide if this is the best way to reset the vector of weapons on the floor
    gameObjectsVec.clear();
    monstersVec.clear();

    int level = getLevel();

    // Build layout
    generateLayout(stationaryBoard);

    // Place stairs
    if (level == 4)
    {
        x = 1;
        y = 1;
        while (stationaryBoard[y][x] != ROOM) {
            x = randInt(1, WIDTH - 2);
            y = randInt(1, HEIGHT - 2);
        }
        gameObjectsVec.push_back(std::make_unique<gameObject>(x, y, "&"));
        stationaryBoard[y][x] = GOLDENIDOL;
    }
    else
    {
        x = 1;
        y = 1;
        while (stationaryBoard[y][x] != ROOM) {
            x = randInt(1, WIDTH - 2);
            y = randInt(1, HEIGHT - 2);
        }
        stationaryBoard[y][x] = STAIRCASE;
    }

    //TODO: figue out how to remove the Scroll from previous levels that are left on the ground

    // Place objects
    int obj = randInt(2, 3);
    for (int i = 0; i < obj; i++)
    {
        x = 1;
        y = 1;
        //s = 1;
        s = randInt(1, 7); 
        while (stationaryBoard[y][x] != ROOM) {
            x = randInt(1, WIDTH - 2);
            y = randInt(1, HEIGHT - 2);
        }
        // TODO: Implement Scroll
        switch (s) {
        case 1:
            gameObjectsVec.push_back(std::make_unique<Mace>(x, y, false));
            break;
        case 2:
            gameObjectsVec.push_back(std::make_unique<ShortSword>(x, y, false));
            break;
        case 3:
            gameObjectsVec.push_back(std::make_unique<LongSword>(x, y, false));
            break;
        case 4:
            gameObjectsVec.push_back(std::make_unique<armorScroll>(x, y)); 
            break;
        case 5:
            gameObjectsVec.push_back(std::make_unique<strengthScroll>(x, y)); 
            break;
        case 6:
            gameObjectsVec.push_back(std::make_unique<healthScroll>(x, y)); 
            break;
        case 7:
            gameObjectsVec.push_back(std::make_unique<dexterityScroll>(x, y)); 
            break;
        default:
            cout << "failed switch" << endl;
        }
    }

    // Place player
    x = 1;
    y = 1;
    while (stationaryBoard[y][x] == WALL) {
        x = randInt(1, WIDTH - 2);
        y = randInt(1, HEIGHT - 2);
    }
    player.setPosition(x, y);

    // Place monsters
    int m = randInt(2, 5 * (level + 1) + 1);
    //int m = 1; // TODO: Random number of monsters
    for (int i = 0; i < m; i++)
    {
        x = 1;
        y = 1;
        if(level >= 3) // dragons can appear on level 3+
        { 
            s = randInt(1, 4);
        }
        else if (level >= 2) // Bogeyman can appear on level 2+
        {
            s = randInt(1, 3);
        }
        else // Snakewoman and Goblin can appear on any level  
        {
            s = randInt(1, 2);
        }

        while (stationaryBoard[y][x] == WALL || stationaryBoard[y][x] == '@' || stationaryBoard[y][x] == 'B' || stationaryBoard[y][x] == 'D' || stationaryBoard[y][x] == 'G' || stationaryBoard[y][x] == 'S') {
            x = randInt(1, WIDTH - 2);
            y = randInt(1, HEIGHT - 2);
        }
        switch (s) {
            // TODO: Implement monsters
        case 1:
             monstersVec.push_back(std::make_unique<Goblin>(x, y, m_goblinSmellDistance, this));
             break;
        case 2:
            //  monstersVec.push_back(std::make_unique<Snakewoman>(x, y, this));
             break;
        case 3:
            monstersVec.push_back(std::make_unique<Bogeyman>(x, y, this));
            break;
        case 4:
            monstersVec.push_back(std::make_unique<Dragon>(x, y, this));
            break;

         default:
            cout << "failed switch" << endl;
        }
    }

    board = stationaryBoard;

}



int Game::getLevel() const
{
    return level;
}

void Game::newLevel()
{
    level++;
    generateBoard();
}


void Game::renderBoard()
{
    // Render all active elements onto 'board
    board = stationaryBoard;

    // Render the Game Objects

    //TODO: implement Scroll
    // switch the letters to ')'
    for (const auto& obj : gameObjectsVec) {
        int x = obj->getX();
        int y = obj->getY();

        // Use dynamic_cast to determine the type of gameObject
        if (dynamic_cast<Mace*>(obj.get())) {
            board[y][x] = ')'; // Mace symbol
        }
        else if (dynamic_cast<ShortSword*>(obj.get())) {
            board[y][x] = ')'; // Short Sword symbol
        }
        else if (dynamic_cast<LongSword*>(obj.get())) {
            board[y][x] = ')'; // Long Sword symbol
        }
        else if (dynamic_cast<MagicAxe*>(obj.get())) {
            board[y][x] = ')'; // Magic Axe symbol
        }
        else if (dynamic_cast<MagicFang*>(obj.get())) {
            board[y][x] = ')'; // Magic Fang symbol
        }
        else if (dynamic_cast<Scroll*>(obj.get())) {
            board[y][x] = '?'; // Scroll symbol
        }

    }
    // Render the Monsters
    for (auto it = monstersVec.begin(); it != monstersVec.end(); ++it) {
        int x = (*it)->getX();
        int y = (*it)->getY();


        if (dynamic_cast<Bogeyman*>(it->get())) {
            board[y][x] = 'B';
        }
        else if (dynamic_cast<Snakewoman*>(it->get())) {
            board[y][x] = 'S';
        }
        else if (dynamic_cast<Dragon*>(it->get())) {
            board[y][x] = 'D';
        }
        else if (dynamic_cast<Goblin*>(it->get())) {
            board[y][x] = 'G';
        }
    }

    // Render the Player
    int playerX = player.getX();
    int playerY = player.getY();
    board[playerY][playerX] = '@';
}

void Game::display()
{
    clearScreen();
    for (int i = 0; i < HEIGHT; ++i)
    {
        for (int j = 0; j < WIDTH; ++j)
        {
            cout << board[i][j];
        }
        cout << endl;
    }
    cout << "Level: " << getLevel() << ", Hit points: " << player.getHP() << ", Armor: " << player.getArmor() << ", Strength: " << player.getStrength() << ", Dexterity: " << player.getDexterity() << endl;
    // Action lines
    cout << endl << m_actionLines;

    m_actionLines = "";
}

void Game::endGame( char state)
{
    gameOver = true;
    switch (state)
    {
    case 'l':
        //TODO: add losing statement line 
        // post game loss sequence
        addActionLine("Press q to exit game.");
        display();
        while (getCharacter() != 'q')
        {
            // wait for q press

        }
        clearScreen();
        break;
    case 'w':
        //TODO: add case for golden idol
        // post game win sequence
        addActionLine("Congratulations, you won! /n Press q to exit game.");
        display();
        while (getCharacter() != 'q')
        {
            // wait for q press

        }
        clearScreen();
        break;
    case 'q':
        //TODO: add case for quitting (properly, theirs is press any key)
        addActionLine("Press any key to close this window . . .");
        display();
        // post game quit sequence
        while (!getCharacter())
        {
            // wait for key press

        }
        clearScreen();
        break;
    default:
        break;
    }

}

Player& Game::getPlayer()
{
    return player;
}
std::vector<std::vector<char>>& Game::getBoard()
{
    return board;
}
std::vector<std::unique_ptr<Monster>>& Game::getMonstersVec()
{
    return monstersVec;
}
std::vector<std::unique_ptr<gameObject>>& Game::getGameObjectsVec()
{
    return gameObjectsVec;
}
std::vector<std::unique_ptr<gameObject>>& Game::getInventory()
{
    return inventory;
}

void Game::addActionLine(std::string line)
{
    m_actionLines += (line + '\n');
}

//////////////////////
// MARK: Player Turn
//////////////////////

bool Game::playerTurn(char input)
{
    // 1 in 10 chance of regaining hit point
    if (trueWithProbability(1/10))
    {
        player.setHP(player.getHP() + 1);
    }
    bool turn = false;
    switch (input) {
    case ARROW_UP:
        player.move(0);
        break;
    case ARROW_DOWN:
        player.move(1);
        break;
    case ARROW_LEFT:
        player.move(2);
        break;
    case ARROW_RIGHT:
        player.move(3);
        break;
    case 'g':
        turn = grab();
        break;
    case '>':
        turn = descend();
        break;
    case 'q':
        endGame('q');
        break;
    case 'c':
        turn = cheat();
        break;
    default:
        return false;
        break;
    }
    return true;
}
bool Game::grab()
{
    // Can't overfill inventory
    if (inventory.size() == 26) 
        return false;

    for (auto it = gameObjectsVec.begin(); it != gameObjectsVec.end(); ) {
        int x = (*it)->getX();
        int y = (*it)->getY();

        if (player.getX() == x && player.getY() == y) {
            if ((*it)->getName() == "&") {
                endGame('w');
                break;
            } else {
                inventory.push_back(std::move(*it)); // Move the object to inventory
                it = gameObjectsVec.erase(it); // Erase the object from the vector
                std::cout << "added item to inventory. Inventory is now of size: " << inventory.size() << std::endl;
                break;
            }
        } else {
            ++it; // Move to the next element
        }
    }
    return false;
}
void Game::displayInventory()
{
    clearScreen();
    std::cout << "Inventory:" << std::endl;

    char prefix = 'a';
    
    for (auto it = inventory.begin(); it != inventory.end(); it++) {
        std::string name = (*it)->getName();
        std::cout << prefix << ". " << name << std::endl;
        prefix++;
    }
}
bool Game::descend()
{
    if ((stationaryBoard[player.getY()][player.getX()]) == '>')
    {
        newLevel();
        cout << "new level" << endl;
        return true;
    }
    return false;
}
bool Game::quit()
{
    gameOver = true;
    return true;
}
bool Game::cheat()
{
    player.setStrength(9);
    player.setMaxHP(50);
    return true;
}

//////////////////////
// MARK: Monsters Turn
//////////////////////

void Game::monstersTurn()
{
    for (auto it = monstersVec.begin(); it != monstersVec.end(); ++it) {
        if ((*it)->getName() == "Dragon")//each turn a dragon takes, it has a 1/10 possibility of regaining a hit point
        {
            if (trueWithProbability(1/10))
            {
                (*it)->setHP((*it)->getHP() + 1);
            }
        }
        if ((*it)->getDist(player.getY(), player.getX(), (*it)->getY(), (*it)->getX()) == 1)
        {
            (*it)->attack();
        }
        else if (dynamic_cast<Bogeyman*>(it->get()))
        {
            (*it)->move();

        }
        else if (dynamic_cast<Snakewoman*>(it->get()))
        {
            (*it)->move();

        }
        else if (dynamic_cast<Dragon*>(it->get()))
        {
            (*it)->move();

        }
        else if (dynamic_cast<Goblin*>(it->get()))
        {
            (*it)->move();
        }
    }
}