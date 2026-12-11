//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class implementation for the Monster class

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Monster.h"
#include "Party.h"
using namespace std;

Monster::Monster()
{
    level_ = 1;
    health_ = 5;
    attack_ = 2;
    name_ = "Default The Terrible";
    srand(time(0));
}
Monster::Monster(string name, int level)
{
    level_ = level;
    name_ = name;
    //basing attack and level off of health
    //will probabaly have a battle be adding up something from party memebers 
    //then subtracting the attack of the monster from the party memebers
    //having food be able to heal party memebers
    health_ = level_ * 5;
    attack_ = level_ * 2;
    srand(time(0));
}

int Monster::getLevel()
{
    return level_;
}
string Monster::getName()
{
    return name_;
}
int Monster::getAttack()
{
    return attack_;
}
int Monster::getHealth()
{
    return health_;
}

void Monster::setLevel(int level)
{
    level_ = level;
}
void Monster::setName(string name)
{
    name_ = name;
}
void Monster::setAttack(int attack)
{
    attack_ = attack;
}
void Monster::setHealth(int health)
{
    health_ = health;
}

void Monster::printStats()
{
    cout << "==============================" << endl;
    cout << "Name: " << name_ << endl;
    cout << "Health: " << health_ << endl;
    cout << "Attack: " << attack_ << endl;
    cout << "==============================" << endl;
}

/*
get a raondom number between 1 and 10
multuiply by the monsters level, then add the monsters level
return that number
*/
int Monster::getGoldDropped()
{
    int gold_dropped;

    gold_dropped = (rand() % 10 + 1) * level_ + level_;

    return gold_dropped;
}
/*
get a random number between 1 and 10
if that random number is less than or equal to the monsters level + 2
    return true
    the monster dropped a treasure
return false
the monster did not drop a treasure
*/
bool Monster::treasureDropBool()
{
    int treasure_chance = 0;

    treasure_chance = (rand() % 10 + 1);

    if (treasure_chance <= 2 + level_)
    {
        return true;
    }

    return false;
}
/*
ingredients dropped is equal to a random number between 1 and 10 times the monsters level plus the monsters level
return ingredients dropped
*/
int Monster::getIngredientsDropped()
{
    int ingredients_dropped;

    ingredients_dropped = (rand() % 10 + 1) * level_ + level_;

    return ingredients_dropped;
}