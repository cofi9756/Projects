//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class definition for the Party class

#ifndef PARTY_H

#define PARTY_H

#include<iostream> 
#include <vector>
#include "PartyMember.h"
#include "Monster.h"
using namespace std;

class Party 
{
    public:
    Party();
    Party(string, string, string, string, string);

    int getFood();
    int getPartyStored();
    int getPartySize();
    int getCookwareSize();
    int getGold();
    int getKeys();
    int getRoomsExplored();
    int getWizardAnger();
    int getMonstersKilled();
    int getMonsterSize();
    int getMonstersStored();
    Monster getMonsterAt(int);
    string getCookwareAt(int);
    PartyMember getPartyMemberAt(int);

    void setFood(int);
    void setPartyStored(int);
    void removeCookwareAt(int);
    void setGold(int);
    void setKeys(int);
    void setRoomsExplored(int);
    void setWizardAnger(int);
    void setMonstersKilled(int);
    void setMonstersStored(int);
    void setMonsterAt(Monster, int);
    void setCookwareAt(int, string);
    void setPartyMemberAt(int, PartyMember);
    void printParty();
    void printCookware();
    
    bool removePartyMemberAt(int);
    bool cookwareBreakBool(string);
    int searchCookwareFor(string);
    void addCookware(string);
    void printCookwareNumber();

    void setPartyMemberHealth(int, int);
    void setPartyMemberHunger(int, int);

    void setNumSpear(int);
    void setNumClub(int);
    void setNumRapier(int);
    void setNumBattleaxe(int);
    void setNumLongsword(int);
    void setWeaponsTotal(int);
    void setArmor(int);
    int getWeaponsTotal();
    int getNumSpears();
    int getNumClubs();
    int getNumRapiers();
    int getNumBattleaxes();
    int getNumLongswords();
    int getArmor();
    void printWeaponNumber();

    void setNumRubies(int);
    void setNumNecklaces(int);
    void setNumBracelets(int);
    void setNumCelestine(int);
    void setNumGarnet(int);
    int getNumRubies();
    int getNumNecklaces();
    int getNumBracelets();
    int getNumCelestine();
    int getNumGarnet();
    void printTreasureNumber();

    private:
    int static const party_size_ = 4;
    int static const monster_size_ = 21;
    int food_;
    int party_stored_;
    int cookware_size_;
    int gold_;
    int keys_;
    int rooms_explored_;
    int wizard_anger_;
    int monsters_killed_;
    int monsters_stored_;
    int num_spear_;
    int num_club_;
    int num_rapier_;
    int num_battleaxe_;
    int num_longsword_;
    int armor_;
    int weapons_total_;
    int num_rubies_;
    int num_necklaces_;
    int num_bracelets_;
    int num_celestine_;
    int num_garnet_;
    vector<string> cookware_;
    PartyMember party_[party_size_];
    Monster monsters_[monster_size_];
};

#endif