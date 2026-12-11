//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class definition for the Player class

#ifndef PLAYER_H

#define PLAYER_H

#include<iostream> 
#include <string>
using namespace std;

class Player 
{
    public:
    Player();
    Player(string);

    int getHunger();
    bool getStatus();
    int getHealth();
    string getName();

    void setHunger(int);
    void setStatus(bool);
    void setHealth(int);
    void setName(string);

    void printPlayer();

    private:
    int hunger_;
    bool alive_;
    int health_;
    string name_;
};

#endif