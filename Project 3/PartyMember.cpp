//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class implementation for the PartyMember class

#include <iostream>
#include <string>
#include "PartyMember.h"
using namespace std;

PartyMember::PartyMember()
{
    hunger_ = 100;
    health_ = 100;
    alive_ = true;
    name_ = "Defaultey The Great";
}
PartyMember::PartyMember(string name)
{
    hunger_ = 100;
    health_ = 100;
    alive_ = true;
    name_ = name;
}

int PartyMember::getHealth()
{
    return health_;
}
int PartyMember::getHunger()
{
    return hunger_;
}
bool PartyMember::getStatus()
{
    return alive_;
}
string PartyMember::getName()
{
    return name_;
}

void PartyMember::setHealth(int health)
{
    health_ = health;
}
void PartyMember::setHunger(int hunger)
{
    hunger_ = hunger;
}
void PartyMember::setStatus(bool status)
{
    alive_ = status;
}
void PartyMember::setName(string name)
{
    name_ = name;
}

void PartyMember::printMember()
{
    cout << "==============================" << endl;
    cout << "Name: " << name_ << endl;
    cout << "Health: " << health_ << endl;
    cout << "Hunger: " << hunger_ << endl;
    cout << "==============================" << endl;
}