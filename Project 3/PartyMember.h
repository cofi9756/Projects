//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class definition for the PartyMember class

#ifndef PARTYMEMBER_H

#define PARTYMEMBER_H

#include<iostream> 
#include <string>
using namespace std;

class PartyMember
{
    public: 
    PartyMember();
    PartyMember(string);

    int getHealth();
    int getHunger();
    bool getStatus();
    string getName();
    
    void setHealth(int);
    void setHunger(int);
    void setStatus(bool);
    void setName(string);

    void printMember();

    private:
    int health_;
    int hunger_;
    bool alive_;
    string name_;
};

#endif