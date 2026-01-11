// GameObjects.cpp
#include "GameObjects.h"
#include "Game.h"

gameObject::gameObject(int x, int y, std::string name) : m_x(x), m_y(y), m_name(name), m_held(false)
{}

int gameObject::getX()
{
	return m_x;
}
int gameObject::getY()
{
	return m_y;
}
std::string gameObject::getName()
{
	return m_name;
}
bool gameObject::getHeld()
{
	return m_held;
}
void gameObject::setHeld(bool state)
{
	m_held = state;
}


//_____________________________________________________________________________-
Weapon::Weapon(int x, int y, std::string name, std::string action, int dexterity, int damage, bool held)
	: gameObject(x, y, name), m_action(action), m_dexterity(dexterity), m_damage(damage), m_held(held)
{}

int Weapon::getDexterity()
{
	return m_dexterity;
}
int Weapon::getDamage()
{
	return m_damage;
}

std::string Weapon::getAction()
{
	return m_action;
}

Mace::Mace(int x, int y, bool held)
	: Weapon(x, y, "mace", "swings", 0, 2, held)
{}

ShortSword::ShortSword(int x, int y, bool held)
	: Weapon(x, y, "short sword", "slashes", 0, 2, held)
{}

LongSword::LongSword(int x, int y, bool held)
	: Weapon(x, y, "long sword", "swings", 2, 4, held)
{}

MagicAxe::MagicAxe(int x, int y, bool held)
	: Weapon(x, y, "magic axe", "chops", 5, 5, held) // TODO: find the verb for magic axes
{}

MagicFang::MagicFang(int x, int y, bool held)
	: Weapon(x, y, "magic fangs", "strikes", 3, 2, held)
{}

//_____________________________________________________________________________-
Scroll::Scroll(int x, int y, std::string name, std::string action, bool held)
	: gameObject(x, y, name), m_action(action), m_held(held)
{}

void Scroll::scrollAction(Game* game) {};

//TODO: implement the functions for each scroll
teleportationScroll::teleportationScroll(int x, int y)
	:Scroll(x, y, "teleportation scroll", "insert action here", false)
{}
void teleportationScroll::scrollAction(Game* game)
{
	int x = 1;
	int y = 1;
	Player& player = game->getPlayer();
	std::vector<std::vector<char>>& board = game->getBoard();

	while (board[y][x] == WALL || board[y][x] == 'B' || board[y][x] == 'D' || board[y][x] == 'S' || board[y][x] == 'G') {
		x = randInt(1, WIDTH - 2);
		y = randInt(1, HEIGHT - 2);
	}
	player.setPosition(x, y);

	game->addActionLine("You feel your body wrenched in space and time.");
}


armorScroll::armorScroll(int x, int y)
	:Scroll(x, y, "armor scroll", "insert action here", false)
{}
void armorScroll::scrollAction(Game* game)
{
	Player& player = game->getPlayer();
	player.increaseArmor(randInt(1, 3));

	game->addActionLine("Your armour glows blue.");
}

strengthScroll::strengthScroll(int x, int y)
	:Scroll(x, y, "strength scroll", "insert action here", false)
{}

void strengthScroll::scrollAction(Game* game)
{
	Player& player = game->getPlayer();
	player.increaseStrength(randInt(1, 3));

	game->addActionLine("Your muscles bulge.");
}

healthScroll::healthScroll(int x, int y)
	:Scroll(x, y, "health scroll", "insert action here", false)
{}
void healthScroll::scrollAction(Game* game)
{
	Player& player = game->getPlayer();
	player.increaseMaxHP(randInt(3, 8));

	game->addActionLine("You feel your heart beating stronger.");
}

dexterityScroll::dexterityScroll(int x, int y)
	:Scroll(x, y, "dexterity scroll", "insert action here", false)
{}
void dexterityScroll::scrollAction(Game* game)
{
	Player& player = game->getPlayer();
	player.increaseDexterity(1);

	game->addActionLine("You feel like less of a klutz.");
}