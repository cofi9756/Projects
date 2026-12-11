//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class implementation for the Player class

#include <iostream>
#include <string>
#include "Player.h"
using namespace std;

Player::Player()
{
    hunger_ = 100;
    health_ = 100;
    alive_ = true;
    name_ = "Defaultey The Great";
}
Player::Player(string name)
{
    hunger_ = 100;
    health_ = 100;
    alive_ = true;
    name_ = name;
}

int Player::getHunger()
{
    return hunger_;
}
bool Player::getStatus()
{
    return alive_;
}
int Player::getHealth()
{
    return health_;
}
string Player::getName()
{
    return name_;
}

void Player::setHunger(int hunger)
{
    hunger_ = hunger;
}
void Player::setStatus(bool status)
{
    alive_ = status;
}
void Player::setHealth(int health)
{
    health_ = health;
}
void Player::setName(string name)
{
    name_ = name;
}

void Player::printPlayer()
{
    cout << "==============================" << endl;
    cout << "Name: " << name_ << endl;
    cout << "Health: " << health_ << endl;
    cout << "Hunger: " << hunger_ << endl;
    cout << "==============================" << endl;
}