//GameObjects.h
#ifndef GAMEOBJECTS_INCLUDED
#define GAMEOBJECTS_INCLUDED

#include <string>

class Game;

class gameObject {
public:
	gameObject(int x, int y, std::string name);
	virtual ~gameObject() = default; // Make destructor virtual
	int getX();
	int getY();
	std::string getName();
	bool getHeld();
	void setHeld(bool state);
protected:
	std::string m_name;
	int m_x;
	int m_y;
	bool m_held;

};


class Weapon : public gameObject {
public:
	Weapon(int x, int y, std::string name, std::string action, int dexterity, int damage, bool held);
	virtual ~Weapon() = default; // Make destructor virtual

	int getDexterity();
	int getDamage();
	std::string getAction();

protected:
	std::string m_action;
	int m_dexterity;
	int m_damage;
	bool m_held;

};

class Mace : public Weapon {
public:
	Mace(int x, int y, bool held);
	virtual ~Mace() = default; // Make destructor virtual
};

class ShortSword : public Weapon {
public:
	ShortSword(int x, int y, bool held);
	virtual ~ShortSword() = default; // Make destructor virtual
};

class LongSword : public Weapon {
public:
	LongSword(int x, int y, bool held);
	virtual ~LongSword() = default; // Make destructor virtual
};

class MagicAxe : public Weapon {
public:
	MagicAxe(int x, int y, bool held);
	virtual ~MagicAxe() = default; // Make destructor virtual
};

class MagicFang : public Weapon {
public:
	MagicFang(int x, int y, bool held);
	//FUNCTIONS TO PUT DEFENDER TO SLEEP
	// NEED TO CHANGE/IMPLEMENT_______________________________________________
	virtual ~MagicFang() = default; // Make destructor virtual
};


class Scroll : public gameObject {
public:
	Scroll(int x, int y, std::string name, std::string action, bool held);
	virtual void scrollAction(Game* game);

protected:
	std::string m_action;
	bool m_held;

};
// NOT SURE IF I NEED THESE _______________________________________________
class teleportationScroll : public Scroll {
public:
	teleportationScroll(int x, int y);
	void scrollAction(Game* game);
};

class armorScroll : public Scroll {
public:
	armorScroll(int x, int y);
	void scrollAction(Game* game);
};

class strengthScroll : public Scroll {
public:
	strengthScroll(int x, int y);
	void scrollAction(Game* game);
};

class healthScroll : public Scroll {
public:
	healthScroll(int x, int y);
	void scrollAction(Game* game);
};

class dexterityScroll : public Scroll {
public:
	dexterityScroll(int x, int y);
	void scrollAction(Game* game);
};
#endif // ACTORS_INCLUDED
