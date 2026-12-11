//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is the class implementation for the Party class

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "Party.h"
#include "PartyMember.h"
#include "Monster.h"
using namespace std;

Party::Party()
{
    food_ = 5;
    gold_ = 100;
    keys_ = 0;
    rooms_explored_ = 0;
    wizard_anger_ = 0;
    party_stored_ = 0;
    monsters_killed_ = 0;
    monsters_stored_ = 0;
    num_spear_ = 0;
    num_club_ = 0;
    num_rapier_ = 0;
    num_battleaxe_ = 0;
    num_longsword_ = 0;
    weapons_total_ = 0;
    armor_ = 0;
    num_rubies_ = 0;
    num_necklaces_ = 0;
    num_bracelets_ = 0;
    num_celestine_ = 0;
    num_garnet_ = 0;

    //going though and setting every party memeber in the array to the default
    for (int i = 0; i < party_size_; i++)
    {
        party_[i] = PartyMember();

        party_stored_++;
    }

    //going though and setting every party memeber in the array to the default
    for (int i = 0; i < monster_size_; i++)
    {
        monsters_[i] = Monster();

        monsters_stored_++;
    }
}
Party::Party(string party1, string party2, string party3, string party4, string filename)
{
    ifstream fin;
    string line, name;
    int line_length, level;

    party_[0] = PartyMember(party1);
    party_[1] = PartyMember(party2);
    party_[2] = PartyMember(party3);
    party_[3] = PartyMember(party4);

    party_stored_ = 4;
    food_ = 5;
    gold_ = 100;
    keys_ = 0;
    rooms_explored_ = 0;
    wizard_anger_ = 0;
    monsters_killed_ = 0;
    monsters_stored_ = 0;
    num_spear_ = 0;
    num_club_ = 0;
    num_rapier_ = 0;
    num_battleaxe_ = 0;
    num_longsword_ = 0;
    weapons_total_ = 0;
    armor_ = 0;
    num_rubies_ = 0;
    num_necklaces_ = 0;
    num_bracelets_ = 0;
    num_celestine_ = 0;
    num_garnet_ = 0;

    fin.open(filename);

    while (!fin.eof() && monsters_stored_ < monster_size_)
    {
        getline(fin, line);

        line_length = line.length();

        for (int i = 0; i < line_length; i++)
        {
            if (line[i] == ',')
            {
                name = (line.substr(0, i)); //name

                level = stoi(line.substr(i + 1)); //level

                monsters_[monsters_stored_] = Monster(name, level);

                monsters_stored_++;
            }
        }
    } 

    fin.close();  
}

int Party::getFood()
{
    return food_;
}
int Party::getPartyStored()
{
    return party_stored_;
}
int Party::getPartySize()
{
    return party_size_;
}
int Party::getCookwareSize()
{
    return cookware_.size();
}
int Party::getGold()
{
    return gold_;
}
int Party::getKeys()
{
    return keys_;
}
int Party::getRoomsExplored()
{
    return rooms_explored_;
}
int Party::getWizardAnger()
{
    return wizard_anger_;
}
int Party::getMonstersKilled()
{
    return monsters_killed_;
}
int Party::getMonsterSize()
{
    return monster_size_;
}
int Party::getMonstersStored()
{
    return monsters_stored_;
}
Monster Party::getMonsterAt(int position)
{
    if (position < monster_size_)
    {
        return monsters_[position];
    }
}
string Party::getCookwareAt(int position)
{
    if (position < cookware_.size())
    {
        return cookware_.at(position);
    }
}
PartyMember Party::getPartyMemberAt(int position)
{
    if (position < party_size_)
    {
        return party_[position];
    }
}

void Party::setFood(int food)
{
    food_ = food;
}
void Party::setPartyStored(int party_stored)
{
    if (party_stored < party_size_)
    {
        party_stored_ = party_stored;
    }
}
/*
parameters: position just the position of the cookware that should be removed
a for loop that goes through the whole cookware vector
sets the cookware at the position passed into the function +i to the cookware at position + i + 1
essentially sets the position passed in to the next
sets 0 to 1, 1 to 2, 2 to 3, etc.
do a pop_back at the very end of the function becasue this function creates a duplicate cookware in the last position 
*/
void Party::removeCookwareAt(int position)
{
    /*
    this will remove the cookware present at the passed in position
    then move every element after that forward one to make the output readable
    this requires no changing of variables as the vector will change itself 
    */

    for (int i = 0; i < cookware_.size() - position - 1; i++)
    {
        cookware_.at(position+i) = cookware_.at(position+i+1);
    }

    cookware_.pop_back();
}
void Party::setGold(int gold)
{
    gold_ = gold;
}
void Party::setKeys(int keys)
{
    keys_ = keys;
}
void Party::setRoomsExplored(int rooms_explored)
{
    rooms_explored_ = rooms_explored;
}
void Party::setWizardAnger(int wizard_anger)
{
    wizard_anger_ = wizard_anger;
}
void Party::setMonstersKilled(int monsters_killed)
{
    monsters_killed_ = monsters_killed;
}
void Party::setMonstersStored(int monsters_stored)
{
    monsters_stored_ = monsters_stored;
}
void Party::setMonsterAt(Monster monster, int position)
{
    monsters_[position] = monster;
}
void Party::setCookwareAt(int position, string cookware)
{
    /*
    this will put the cookware passed int into the position passed in
    this function will need to check the position to make sure that the position is legal
    though most of those checks will likely be behind the scenes 
    i might also need to check every position olf the array becasue i am unsure if
    you can own multiple copies of one cookware
    */
    if (position < cookware_.size())
    {
        cookware_.at(position) = cookware;
    }
}
void Party::setPartyMemberAt(int position, PartyMember member)
{
    /*
    this will put the party memeber passed in the position passed in
    this function will also need to check to make sure the position is legal
    this funcion will likely be usless, but every attribute needs a setter
    and if i add some sort of revival stone or random party encounter
    this function will become useful
    */

    if (position < party_size_)
    {
        party_[position] = member;
    }
}
void Party::printParty()
{
    cout << "================================" << endl;
    for (int i = 0; i < party_stored_; i++)
    {
        cout << i << ": " << party_[i].getName() << " Hunger: " << party_[i].getHunger() << " Health: " << party_[i].getHealth() << endl;
    }
    cout << "================================" << endl;
}

void Party::printCookware()
{
    cout << "================================" << endl;
    for (int i = 0; i < cookware_.size(); i++)
    {
        cout << i << ": " << cookware_[i] << endl;
    }
    cout << "================================" << endl;
}
/*
parameters position the position of the party member that must be removed
first checking if the passed in position is less than the party size
if it is
    a for loop to go trhough the party array
    sets the party member at position+i to the party member at position + i + 1
    essentially sets 0 to 1, 1 to 2, 2 to 3
    then reduces the amount of party stored by 1
    return true
if the position is greater than party size
    return false
*/
bool Party::removePartyMemberAt(int position)
{
    /*
    this will remove the party member at the passed in position 
    there will need to be a check to make sure the passed in position is legal
    this function will really only be used when a party member dies 
    it will also move all the other party members up one position 
    returns a true if the member was successfully removed
    */

    if (position < party_size_)
    {
        for (int i = 0; i < party_size_ - position - 1; i++)
        {
            party_[position+i] = party_[position+i+1];
        }

        party_stored_ = party_stored_ - 1;

        return true;
    }

    return false;
}
/*
parameters: cookware is a string so the function knows which cookware to calculate for
seed the random function here, just incase it was not seeded before
if cookware = "P"
    get a random number between 1 and 100
    if the random number is less than or equal to 25
        return true
        cookware broke
    else
        return false 
        cookware did not break
if cookware = "F"
    get a random number between 1 and 100
    if the random number is less than or equal to 10
        return true
        cookware broke
    else
        return false 
        cookware did not break
if cookware = "C"
    get a random number between 1 and 100
    if the random number is less than or equal to 5
        return true
        cookware broke
    else
        return false 
        cookware did not break
*/
bool Party::cookwareBreakBool(string cookware)
{
    /*
    this will have a switch case with every possible cookware name 
    it will then compare the cookware to every switch statement 
    every switch statement will have the chances of the cookware breaking under it
    if the cookwrae breaks it will call the remove cookware function 
    then return a true
    if the cookware does not break then it will just return a false 
    */
    srand(time(0));
    int chance = 0;

    if (cookware == "P")
    {
        chance = rand() % 100 + 1;
        if (chance <= 25)
        {
            return true;
        }
        else 
        {
            return false;
        }
    }
    if (cookware == "F")
    {
        chance = rand() % 100 + 1;
        if (chance <= 10)
        {
            return true;
        }
        else 
        {
            return false;
        }
    }
    if (cookware == "C")
    {
        chance = rand() % 100 + 1;
        if (chance <= 2)
        {
            return true;
        }
        else 
        {
            return false;
        }
    }

    return false;
}
/*
parameters: cookware the string to searhc for within the cookware vector
a for loop that goes through the cookware vector
returns the positionof the first matching cookware it finds (does not matter if there are multiple becasue just one is needed)
if it cannot find the passed in string, it returns a -1
*/
int Party::searchCookwareFor(string cookware)
{
    for (int i = 0; i < cookware_.size(); i++)
    {
        if (cookware_.at(i) == cookware)
        {
            return i;
        }
    }

    return -1;
}
void Party::addCookware(string cookware)
{
    cookware_.push_back(cookware);
}
/*
create 3 integer variables num_p, num_c, and num_f and set all of them to 0
a for loop goes through the entire cookware vector
checks if the current thing in the cookware vector is equal to "P", "F", or "C"
    if equal to "P"
        increase num_p by 1
    if equal to "C"
        increase num_c by 1
    if equal to "F"
        increase num_f by 1
print the number of cookware (print num_p, num_c, num_f
*/
void Party::printCookwareNumber()
{
    int num_p = 0, num_c = 0, num_f = 0;

    for (int i = 0; i < cookware_.size(); i++)
    {
        if (cookware_.at(i) == "P")
        {
            num_p++;
        }
        else if (cookware_.at(i) == "F")
        {
            num_f++;
        }
        else if (cookware_.at(i) == "C")
        {
            num_c++;
        }
    }

    cout << "|   Cookware  | P: " << num_p << " F: " << num_f << " C: " << num_c;
}

/*
these two functions edit the health and hunger of a party member at a specific postion 
they accept two parameters, the position of the party member and the new health or hunger value
these two function check if the position is less than the party stored 
if the position is less than party stored
    set the party member's hunger or health at that position to the passed in hunger or health
these function are neccessary becasue I cannot edit hunger and health outside of the class
I am not sure why I am not allowed to edit these values outside of the class, but these functions were not complex to write
*/
void Party::setPartyMemberHealth(int position, int health)
{
    if (position < party_stored_)
    {
        party_[position].setHealth(health);
    }
}
void Party::setPartyMemberHunger(int position, int hunger)
{
    if (position < party_stored_)
    {
        party_[position].setHunger(hunger);
    }
}

void Party::setNumSpear(int num_spear)
{
    num_spear_ = num_spear;
}
void Party::setNumClub(int num_club)
{
    num_club_ = num_club;
}
void Party::setNumRapier(int num_rapier)
{
    num_rapier_ = num_rapier;
}
void Party::setNumBattleaxe(int num_battleaxe)
{
    num_battleaxe_ = num_battleaxe;
}
void Party::setNumLongsword(int num_longsword)
{
    num_longsword_ = num_longsword;
}
void Party::setWeaponsTotal(int weapons_total)
{
    if (weapons_total < 5)
    {
        weapons_total_ = weapons_total;
    }
}
void Party::setArmor(int armor)
{
    armor_ = armor;
}
int Party::getWeaponsTotal()
{
    return weapons_total_;
}
int Party::getNumSpears()
{
    return num_spear_;
}
int Party::getNumClubs()
{
    return num_club_;
}
int Party::getNumRapiers()
{
    return num_rapier_;
}
int Party::getNumBattleaxes()
{
    return num_battleaxe_;
}
int Party::getNumLongswords()
{
    return num_longsword_;
}
int Party::getArmor()
{
    return armor_;
}
void Party::printWeaponNumber()
{
    cout << "|   Weapons   | C: " << num_club_ << " S: " << num_spear_ << " R: " << num_rapier_ << " B: " << num_battleaxe_ << " L: " << num_longsword_;
}

void Party::setNumRubies(int num_rubies)
{
    num_rubies_ = num_rubies;
}
void Party::setNumNecklaces(int num_necklaces)
{
    num_necklaces_ = num_necklaces;
}
void Party::setNumBracelets(int num_bracelets)
{
    num_bracelets_ = num_bracelets;
}
void Party::setNumCelestine(int num_celestine)
{
    num_celestine_ = num_celestine;
}
void Party::setNumGarnet(int num_garnet) 
{
    num_garnet_ = num_garnet;
}
int Party::getNumRubies()
{
    return num_rubies_;
}
int Party::getNumNecklaces()
{
    return num_necklaces_;
}
int Party::getNumBracelets()
{
    return num_bracelets_;
}
int Party::getNumCelestine()
{
    return num_celestine_;
}
int Party::getNumGarnet()
{
    return num_garnet_;
}
void Party::printTreasureNumber()
{
    cout << "|  Treasures  | R: " << num_rubies_ << " N: " << num_necklaces_ << " B: " << num_bracelets_ << " C: " << num_celestine_ << " G: " << num_garnet_;
}