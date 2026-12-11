//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class definition for the Monster class

#ifndef MONSTER_H

#define MONSTER_H

#include<iostream> 
using namespace std;

class Monster 
{
    public:
    Monster();
    Monster(string, int);

    int getLevel();
    string getName();
    int getAttack();
    int getHealth();

    void setLevel(int);
    void setName(string);
    void setAttack(int);
    void setHealth(int);
    void printStats();

    int getGoldDropped();
    bool treasureDropBool();
    int getIngredientsDropped();

    private:
    int level_;
    string name_;
    int attack_;
    int health_;
};

#endif