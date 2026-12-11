//Connor Fishburn
//CSCI-1300-100
//Rec: 1300-102 Ojasvi Bhalerao
//Project 3
//this program is a game called dungeon escape

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include <cctype>
#include "Monster.h"
#include "Party.h"
#include "PartyMember.h"
#include "Player.h"
#include "Map.h"
using namespace std;

void checkRemovePartyHealth();
void checkRemovePartyHunger();
void printGameOver();
bool merchantRiddles();
bool rockPaperScissors();
bool writeScore(Party party, Player player, string success);
Party misfortuneCalc(Party party);
int combatCalculations(Party party, int position);
Party merchantMenu(Party party);

int main()
{
    srand(time(0));

    string name1, name2, name3, name4, player_name, user_ans_string;
    int rand1 = 0, rand2 = 0, user_ans = 0, combat = 0, position = 0, gold_dropped = 0, ingredients_dropped = 0, count = 0;
    bool legal_move, correct_answer, treasure_drop, boss, breakage, victory;
    char user_ans_char;

    //telling the user some of the most important info and what I am about to ask for
    cout << "Hark Brave Adventurer, and welcome, to thy quest." << endl;
    cout << "In this game you and four party memebers must traverse a dangerous and spooky dungneon." << endl;
    cout << "In this dungeon there are many dangers, but none more dangerous than the sorcerer!" << endl;
    cout << "Everytime you investigate a tile or move, the sorcerers anger increases by 1, when it reaches 100, that is game over!" << endl;
    cout << "It is also game over if all of your party memebers die or yuou die" << endl;
    cout << "You and your party can die by being attacked by monsters or dying of hunger." << endl;
    cout << "Hunger decreases after most actions, including combat, and can be increased by cooking and eating." << endl;
    cout << "Cooking and eating requires a cooking pot and ingredients, both of which can be bought from merchants." << endl;
    cout << "For you and your party to succeed, you must explore 5 locked rooms placed across the map (marked with an R)" << endl;
    cout << "or defeat all 21 monsters, and then escape the dungeon by going to the exit (marked with an E)" << endl;
    cout << "There are many random dangers that await you, as well as some NPCs that might be willing to sell you some goods." << endl;
    cout << "The price of their goods will increase by 25% after every room is cleared, and they will be hidden until you touch them." << endl;
    cout << "Basically all of this games functions are controlled through menus, including movement." << endl << endl;
    cout << "If at any time you would like to quit, pres 5 to 'Give Up' on the main menu." << endl;
    cout << "Now, when you are ready to begin your adventure enter your name, then you will be asked tou enter your 4 party memebers names." << endl;
    getline(cin, player_name);

    //making a player entity with the users entered player name
    Player player = Player(player_name);

    //asking for the names of the 4 party members
    cout << "Now, your first party memeber." << endl;
    getline(cin, name1);

    cout << "Now, your second party memeber." << endl;
    getline(cin, name2);

    cout << "Now, your third party memeber." << endl;
    getline(cin, name3);

    cout << "Lastly, your fourth party memeber." << endl;
    getline(cin, name4);

    //creating a party with the users entered party names and the monster text file
    Party party = Party(name1, name2, name3, name4, "Monster.txt");

    //telling the user they are about to be taken to the merchant menu
    cout << "Good, quite the party, now you shall first be taken to the merchant menu, then your journey can begin!" << endl;

    //creating the map
    Map map = Map();

    //adding the 5 rooms to the map
    while (map.getRoomCount() != 5)
    {   
        rand1 = rand() % 12 + 1;
        rand2 = rand() % 12 + 1;

        map.addRoom(rand1, rand2);
    }

    //adding the 5 NPC's to the map
    while (map.getNPCCount() != 5)
    {
        rand1 = rand() % 12 + 1;
        rand2 = rand() % 12 + 1;

        map.addNPC(rand1, rand2);
    }

    //taking the user to the merchant menu
    party = merchantMenu(party);

    //the main menu for the entire game
    //5 is the give up function 
    while (user_ans != 5)
    {
        //displaying all the relevant information from the party
        cout << "---------------------------" << endl;
        cout << "|\tStatus\t\t|" << endl;
        cout << "---------------------------" << endl;
        cout << "| Rooms Cleared: " << party.getRoomsExplored() << " | Keys: " << party.getKeys() << " | Wizard Anger: " << party.getWizardAnger() << endl;
        cout << "---------------------------" << endl;
        cout << "|\tInventory\t|" << endl;
        cout << "---------------------------" << endl;
        cout << "|    Gold     | " << party.getGold() << endl;
        cout << "| Ingredients | " << party.getFood() << endl;
        party.printCookwareNumber();
        cout << endl;
        party.printWeaponNumber();
        cout << endl;
        cout << "|    Armor    | " << party.getArmor() << endl;
        party.printTreasureNumber();
        cout << endl;
        cout << "---------------------------" << endl;
        cout << "|\tParty\t\t|" << endl;
        cout << "---------------------------" << endl;
        for (int i = 0; i < party.getPartyStored(); i++)
        {
            cout << "| " << party.getPartyMemberAt(i).getName() << " | Fullness: " << party.getPartyMemberAt(i).getHunger() << endl;
        }

        //displaying the map
        map.displayMap();

        //asking what the user would like to do 
        cout << "Select One:" << endl;
        cout << "1. Move" << endl;
        cout << "2. Investigate" << endl;
        cout << "3. Pick a Fight" << endl;
        cout << "4. Cook and Eat" << endl;
        cout << "5. Give up" << endl;
        cin >> user_ans;

        switch(user_ans)
        {
            //player wants to move
            case 1:
                //asking the user which direction they would like to move in
                cout << "Which direction would you like to move in?" << endl;
                cout << "Up (w)" << endl;
                cout << "Left (a)" << endl;
                cout << "Down (s)" << endl;
                cout << "Right (d)" << endl;
                cin >> user_ans_char;

                //getting a bool variable to check if the movement is legal to tell the user if they 
                //sucessfully moved or not
                legal_move = map.move(user_ans_char);

                if (!legal_move)
                {
                    //telling the user that their move was illegal
                    cout << "Sorry, you cannot move in that direction." << endl;
                }
                else
                {
                    //checking if the space they moved to is explored or not
                    //if the space they moved to is not explored, increase the wizards anger
                    if (!map.isExplored(map.getPlayerRow(), map.getPlayerCol()))
                    {
                        party.setWizardAnger(party.getWizardAnger() + 1);

                        //checking if the wizard's anger is 100, if it is then print a game over
                        if (party.getWizardAnger() == 100)
                        {
                            printGameOver();

                            //calling the function that will write the users score to an external file called "Score.txt"
                            //and getting the bool from the function which tells if it was written or not
                            victory = writeScore(party, player, "Defeat");

                            //telling the user if their score successfully written to the file or not 
                            if (victory)
                            {
                                cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                            }
                            else
                            {
                                cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                            }

                            return 0;
                        }
                    }

                    //checking if the position the player just moved onto is the exit
                    if (map.isDungeonExit(map.getPlayerRow(), map.getPlayerCol()))
                    {
                        //checking if the player has cleared all 5 rooms (ie completed the games objective)
                        if (party.getRoomsExplored() == 5)
                        {
                            //calling the function that will write the users score to an external file called "Score.txt"
                            //and getting the bool from the function which tells if it was written or not
                            victory = writeScore(party, player, "Victory!");

                            //outputting just a small message for the user
                            cout << "Well done brave adventurer! You have defeated this dungeon with all of its challenges!" << endl;
                            cout << "You shall return to your village a hero! How many statues do you think they will make?" << endl;
                            cout << "Generations of children ill be bored by the stories of your heroics!" << endl;
                            cout << "But are you certain that I... I mean... the sorcerer is truly dead?" << endl;
                            cout << "Thats not important now though, well done on clearing the dungeon!" << endl;

                            //telling the user if their score successfully written to the file or not 
                            if (victory)
                            {
                                cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                            }
                            else
                            {
                                cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                            }

                            return 0;
                        }
                        else
                        {
                            //this is output if the user has not completed all 5 rooms and has just touched the exit
                            //it could be useful as just a little reminder of what the user is supposed to be doing 
                            cout << "You have found the exit to this dungeon!, but you have not yet accomplished your goal!" << endl;
                            cout << "Return to the halls of this dungeon and finish your quest!" << endl;
                            cout << "(Your quest is to clear all 5 rooms)" << endl;
                        }
                    }

                    //for loop to go through the party array
                    for (int i = 0; i < party.getPartyStored(); i++)
                    {
                        //getting a random number between 1 and 10
                        rand1 = rand() % 10 + 1;

                        //if the random number is 2 or less (20%), then hunger decreases
                        if (rand1 <= 2)
                        {
                            //decreasing hunger by 1 of the party member
                            party.setPartyMemberHunger(i, party.getPartyMemberAt(i).getHunger() - 1);

                            //checking if that party members hunger is now 0
                            if (party.getPartyMemberAt(i).getHunger() == 0)
                            {
                                //telling the user the member has died of hunger
                                cout << party.getPartyMemberAt(i).getName() << " has died from hunger!" << endl;

                                //removing that party member
                                party.removePartyMemberAt(i);
                            }
                        }
                    }
                }
                break;
            //investigate a space 
            case 2:
                //checking if the users position is the position of an NPC
                if (map.isNPCLocation(map.getPlayerRow(), map.getPlayerCol()))
                {
                    //telling the user that they have found a hidden NPC and telling them they must answer a riddle if they wish to 
                    //buy from the merchant 
                    cout << "You have found a merchant! He requires you to solve a riddle before he will show his wares.";
                    //calling the merchant function 
                    correct_answer = merchantRiddles();
                    //if the user got the correct answer, then the space is explored and the user is sent to the merchant menu
                    if (correct_answer)
                    {
                        map.exploreSpace(map.getPlayerRow(), map.getPlayerCol());

                        party = merchantMenu(party);
                    }
                    //if the user gets the answer wrong, then the merchant taunts them and is removed from the map
                    else
                    {
                        cout << "HA! Nope, goodbye forever loser!" << endl;
                        map.removeNPC(map.getPlayerRow(), map.getPlayerCol());
                    }
                }
                //checking if the users position is the position of a room
                else if (map.isRoomLocation(map.getPlayerRow(), map.getPlayerCol()))
                {   
                    //telling the user that they are attempting to investigate a room and that they SHOULD have a key if they want
                    //to open a room
                    cout << "You have found a room! You may open it with a key and conquer whatever lies within, IF you have a key." << endl;
                    cout << "(If you do not have a key and attempt to open the door, you are presented with a dangerous challenge)" << endl;
                    cout << "Would you like to open it? (y/n)" << endl;
                    cin >> user_ans_char;

                    //if the user answered yes and does not have a key
                    if (user_ans_char == 'y' && party.getKeys() == 0)
                    {
                        //calling the rock paper scissors function 
                        correct_answer = rockPaperScissors();

                        //if the user beats the door in roshambo
                        if (correct_answer)
                        {
                            //grabbing a monster
                            for (int i = 0; i < party.getMonsterSize(); i++)
                            {
                                //getting a monster two levels higher than rooms explored
                                //guarenteeing that i only grab one monster with checking that position is 0
                                //because a room monster will never be a challenge 1 monster by the rules set out
                                //and just setting position to 20 if this is the last room (boss is set to true at 4 rooms cleared)
                                if (boss)
                                {
                                    position = 20;
                                }
                                else if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored() + 2 && position == 0)
                                {
                                    position = i;
                                }
                            }

                            //telling the user what monster they are about to face in combat
                            cout << "You have encountered a " << party.getMonsterAt(position).getName() << "!" << endl;

                            //calling the combat function 
                            combat = combatCalculations(party, position);

                            //checking if the function returned a number greater than 0 (ie the user won)
                            if (combat > 0)
                            {
                                //calculating gold dropped and ingredients dropped
                                //telling the user they have won the day and what they have gained from winning
                                //increasing gold and ingredients 
                                gold_dropped = party.getMonsterAt(position).getGoldDropped();
                                ingredients_dropped = party.getMonsterAt(position).getIngredientsDropped();
                                cout << "Victory!" << endl;
                                cout << "Gained: " << gold_dropped << " gold, " << ingredients_dropped << " ingredients!" << endl;
                                party.setGold(party.getGold() + gold_dropped);
                                party.setFood(party.getFood() + ingredients_dropped);

                                //I have my monsters having a chance to drop treasure, a function in the monster class
                                //calculates the chances of the monster dropping a treasure and returns a bool
                                treasure_drop = party.getMonsterAt(position).treasureDropBool();
                                //if the monster does drop a treasure
                                if (treasure_drop)
                                {
                                    //getting a random number to check what treasure they will drop
                                    rand1 = rand() % 10 + 1;

                                    //monster drops a ruby
                                    if (rand1 >= 1 && rand1 < 3)
                                    {
                                        cout << "You have found a Ruby on the monsters corpse!" << endl;
                                        party.setNumRubies(party.getNumRubies() + 1);
                                    }
                                    //monster drops a necklace
                                    else if (rand1 >= 3 && rand1 < 5)
                                    {
                                        cout << "You have found a Necklace on the monsters corpse!" << endl;
                                        party.setNumNecklaces(party.getNumNecklaces() + 1);
                                    }
                                    //monster drops a bracelet
                                    else if (rand1 >= 5 && rand1 < 7)
                                    {
                                        cout << "You have found a Bracelet on the monsters corpse!" << endl;
                                        party.setNumBracelets(party.getNumBracelets() + 1);
                                    }
                                    //monster drops celestine
                                    else if (rand1 >= 7 && rand1 < 9)
                                    {
                                        cout << "You have found Celestine on the monsters corpse!" << endl;
                                        party.setNumCelestine(party.getNumCelestine() + 1);
                                    }
                                    //monster drops a garnet
                                    else if (rand1 >= 9 && rand1 <= 10)
                                    {
                                        cout << "You have found a Garnet on the monsters corpse!" << endl;
                                        party.setNumGarnet(party.getNumGarnet() + 1);
                                    }
                                }
                                
                                //the user wins, so the space is explored 
                                map.exploreSpace(map.getPlayerRow(), map.getPlayerCol());

                                //getting a random number between 1 and 10
                                rand1 = rand() % 10 + 1;

                                //if the number is 5 or less (50%), then misfortune
                                if (rand1 <= 5)
                                {
                                    //calling the misfortune function
                                    party = misfortuneCalc(party);
                                }

                                //increasing the number of rooms explored
                                party.setRoomsExplored(party.getRoomsExplored() + 1);

                                //setting the boss bool to true if 4 rooms have been cleared
                                if (party.getRoomsExplored() == 4)
                                {
                                    boss = true;
                                }
                            }
                            //the user loses combat with the monster   
                            else if (combat <= 0)
                            {
                                //calculating the amount of gold and ingredients the user loses
                                //telling the user how much they lose and that they lost in the first place
                                //decreasing food and ingredients 
                                ingredients_dropped = rand() % 30 + 1;
                                gold_dropped = party.getGold() / 4;
                                cout << "Defeat!" << endl;
                                cout << "You have lost: " << gold_dropped << " gold and " << ingredients_dropped << " ingredients." <<  endl;
                                party.setGold(gold_dropped);
                                party.setFood(party.getFood() - ingredients_dropped);

                                //for loop to go through the party array to calculate if any of the party members died
                                for (int i = 0; i < party.getPartyStored(); i++)
                                {
                                    //getting a number between 1 and 100
                                    rand1 = rand() % 100 + 1;

                                    //if the party member is wearing armor, which reduces the members chances of dying
                                    //checking if the party member has armor by essentially checking if the amount of party stored
                                    //is equal to or greater than the amount of armor the party has
                                    if (i <= party.getArmor())
                                    {
                                        //5% chance of user dying with armor
                                        //the party member dies if the random number is 5 or less (5% chance)
                                        if (rand1 <= 5)
                                        {
                                            //telling the user which party member died
                                            cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                            //removing the party member
                                            party.removePartyMemberAt(i);
                                        }
                                    }
                                    //the party member does not have armor 
                                    else if (i > party.getArmor())
                                    {
                                        //party members without armor have a 10% chance of dying 
                                        //so if the random number is less than or equal to 10 (10% chance)
                                        if (rand1 <= 10)
                                        {
                                            //telling the user what party member died
                                            cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                            //removing the party member
                                            party.removePartyMemberAt(i);
                                        }
                                    }
                                }

                                //getting a random number between 1 and 10
                                rand1 = rand() % 10 + 1;

                                //if the random number is 3 or less (30%), then misfortune
                                if (rand1 <= 3)
                                {
                                    //calling the misfortune function 
                                    party = misfortuneCalc(party);
                                }

                                //checking if all the party is dead (no more party members are stored)
                                if (party.getPartyStored() == 0)
                                {
                                    //printing the game over message and exiting the program
                                    printGameOver();

                                    //calling the function that will write the users score to an external file called "Score.txt"
                                    //and getting the bool from the function which tells if it was written or not
                                    victory = writeScore(party, player, "Defeat");

                                    //telling the user if their score successfully written to the file or not 
                                    if (victory)
                                    {
                                        cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                                    }
                                    else
                                    {
                                        cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                                    }

                                    return 0;
                                }
                            }

                            //setting position to 0 for the next inevitable run through of this function 
                            position = 0;
                        }
                        //the user loses to the door in roshambo
                        else if (!correct_answer)
                        {
                            //getting a random number between 0 and party stored - 1
                            //so if party stored is 2, i am getting a number between 0 and 1
                            rand1 = rand() % party.getPartyStored();

                            //telling the user which party member has died and what that party member has died from
                            cout << party.getPartyMemberAt(rand1).getName() << " has died from your negligence and lack of roshambo skills! They will likely be missed." << endl;

                            //removing that party member
                            party.removePartyMemberAt(rand1);

                            //decreasing the amount of party stored by 1
                            party.setPartyStored(party.getPartyStored() - 1);

                            //checking if all the party members are dead 
                            //checking if the party stored is 0
                            if (party.getPartyStored() == 0)
                            {
                                //printing the game over message and exiting the program
                                printGameOver();

                                //calling the function that will write the users score to an external file called "Score.txt"
                                //and getting the bool from the function which tells if it was written or not
                                victory = writeScore(party, player, "Defeat");

                                //telling the user if their score successfully written to the file or not 
                                if (victory)
                                {
                                    cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                                }
                                else
                                {
                                    cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                                }

                                return 0;
                            }
                        }
                    }
                    //the user answers yes to open the door and has keys
                    else if (user_ans_char == 'y' && party.getKeys() > 0)
                    {
                        //taking away the key
                        party.setKeys(party.getKeys() - 1);

                        //getting a monster 
                        for (int i = 0; i < party.getMonsterSize(); i++)
                        {
                            //ensuring that i only grab one monster by ensuring that position is equal to 0
                            //this works since a room monster will never be a challenge 1 monster
                            //and just setting position to 20 if this is the last room (boss is set to true at 4 rooms cleared)
                            if (boss)
                            {
                                position = 20;
                            }
                            if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored() + 2 && position == 0)
                            {
                                position = i;
                            }
                        }

                        //telling the user what monster they have encountered
                        cout << "You have encountered a " << party.getMonsterAt(position).getName() << "!" << endl;

                        //calling the combat calculations
                        combat = combatCalculations(party, position);

                        //combat is greater than 0 so the user wins
                        if (combat > 0)
                        {
                            //the user suceeds in defeating the monster 
                            //calculating the amount of gold dropped by the monster and how much ingredients dropped 
                            //telling the user how much gold and ingredients were dropped 
                            //increasing gold and ingredients 
                            gold_dropped = party.getMonsterAt(position).getGoldDropped();
                            ingredients_dropped = party.getMonsterAt(position).getIngredientsDropped();
                            cout << "Victory!" << endl;
                            cout << "Gained: " << gold_dropped << " gold, " << ingredients_dropped << " ingredients!" << endl;
                            party.setGold(party.getGold() + gold_dropped);
                            party.setFood(party.getFood() + ingredients_dropped);
                            //my monsters have a chance of dropping treasures of any value
                            //this member functions calculates the chance of the monster dropping a treasure based on the monsters level
                            treasure_drop = party.getMonsterAt(position).treasureDropBool();
                            //the monster does drop a treausure 
                            if (treasure_drop)
                            {
                                //a random number to see which treasure the monster drops 
                                rand1 = rand() % 10 + 1;

                                //monster drops a ruby
                                if (rand1 >= 1 && rand1 < 3)
                                {
                                    cout << "You have found a Ruby on the monsters corpse!" << endl;
                                    party.setNumRubies(party.getNumRubies() + 1);
                                }
                                //monster drops a necklace
                                else if (rand1 >= 3 && rand1 < 5)
                                {
                                    cout << "You have found a Necklace on the monsters corpse!" << endl;
                                    party.setNumNecklaces(party.getNumNecklaces() + 1);
                                }
                                //monster drops a bracelet
                                else if (rand1 >= 5 && rand1 < 7)
                                {
                                    cout << "You have found a Bracelet on the monsters corpse!" << endl;
                                    party.setNumBracelets(party.getNumBracelets() + 1);
                                }
                                //monster drops celestine 
                                else if (rand1 >= 7 && rand1 < 9)
                                {
                                    cout << "You have found Celestine on the monsters corpse!" << endl;
                                    party.setNumCelestine(party.getNumCelestine() + 1);
                                }
                                //monster drops a garnet
                                else if (rand1 >= 9 && rand1 <= 10)
                                {
                                    cout << "You have found a Garnet on the monsters corpse!" << endl;
                                    party.setNumGarnet(party.getNumGarnet() + 1);
                                }
                            }

                            //exploring the space since the user won against the monster 
                            map.exploreSpace(map.getPlayerRow(), map.getPlayerCol());
                            
                            //getting a random number between 1 and 10
                            rand1 = rand() % 10 + 1;

                            //if the random number is 5 or less (50%), then misfortune
                            if (rand1 <= 5)
                            {
                                //calling the misfortune function 
                                party = misfortuneCalc(party);
                            }

                            //increasing the number of rooms explored since the player won against the monster
                            party.setRoomsExplored(party.getRoomsExplored() + 1);

                            //setting the boss bool to true if 4 rooms have been cleared
                            if (party.getRoomsExplored() == 4)
                            {
                                boss = true;
                            }
                        }   
                        //combat score less than or equal to 0 means the user loses the fight against the monster
                        else if (combat <= 0)
                        {
                            //calculating the ingredients lost and gold lost 
                            //telling the user they have lost the fight and what they lose 
                            //decreasing ingredients and gold 
                            ingredients_dropped = rand() % 30 + 1;
                            gold_dropped = party.getGold() / 4;
                            cout << "Defeat!" << endl;
                            cout << "You have lost: " << gold_dropped << " gold and " << ingredients_dropped << " ingredients." <<  endl;
                            party.setGold(gold_dropped);
                            party.setFood(party.getFood() - ingredients_dropped);

                            //for loop to go through the party array to see if party member dies 
                            for (int i = 0; i < party.getPartyStored(); i++)
                            {
                                //random number between 1 and 100 to get a percentage 
                                rand1 = rand() % 100 + 1;

                                //checking if the party member has armor, which decreases the party members chances of dying by 5%
                                //checking if the party member has armor by seeing if the party stored (i) is less than or equal 
                                //to the amount of armor stored 
                                if (i <= party.getArmor())
                                {
                                    //if the random number is less than or equal to 5 (5%) party member dies 
                                    if (rand1 <= 5)
                                    {
                                        //telling the user which party member died 
                                        cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                        //removing the party member
                                        party.removePartyMemberAt(i);
                                    }
                                }
                                //this is if the party member does not have armor 
                                //ie party stored (i) is greater than the amount of armor stored
                                else if (i > party.getArmor())
                                {
                                    //the party member has a 10% chance of dying without armor 
                                    //if the random number is less than or equal to 10 (10%)
                                    if (rand1 <= 10)
                                    {
                                        //telling the user which party member has died 
                                        cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                        //removing the party member 
                                        party.removePartyMemberAt(i);
                                    }
                                }
                            }

                            //random number between 1 and 10
                            rand1 = rand() % 10 + 1;

                            //if the random number is 3 or less (30%), then misfortune
                            if (rand1 <= 3)
                            {
                                //calling the misfortune function 
                                party = misfortuneCalc(party);
                            }

                            //checking if all the party members are dead
                            //ie if party stored is 0
                            if (party.getPartyStored() == 0)
                            {
                                //printing the game over message and exiting the program
                                printGameOver();

                                //calling the function that will write the users score to an external file called "Score.txt"
                                //and getting the bool from the function which tells if it was written or not
                                victory = writeScore(party, player, "Defeat");

                                //telling the user if their score successfully written to the file or not 
                                if (victory)
                                {
                                    cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                                }
                                else
                                {
                                    cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                                }

                                return 0;
                            }
                        }

                        //setting the position to 0 when this is inevitably used again
                        position = 0;
                    }
                }
                //there is nothing special about this space, it is a normal space
                else
                {
                    //getting a random number between 1 and 10
                    rand1 = rand() % 10 + 1;

                    //find a key case
                    if (rand1 == 1)
                    {
                        //telling the user they found a key and increasing the key coutn by one
                        cout << "You have found a key!" << endl;
                        party.setKeys(party.getKeys() + 1);
                    }
                    //find a treausre case
                    else if (rand1 > 1 && rand1 <= 3)
                    {
                        cout << "You find a treasure!" << endl;

                        switch (party.getRoomsExplored())
                        {
                            //garnet (least valuable)
                            case 1:
                                //telling the user they found a garnet and increasing garnet by 1
                                cout << "You find a Garnet!" << endl;
                                party.setNumGarnet(party.getNumGarnet() + 1);
                                break;
                            //celestine
                            case 2:
                                //telling the user they found celestine and increasing celestine by 1
                                cout << "You find Celestine!" << endl;
                                party.setNumCelestine(party.getNumCelestine() + 1);
                                break;
                            //bracelet
                            case 3:
                                //telling the user they found a bracelet and increasing bracelets by 1
                                cout << "You find a Bracelet!" << endl;
                                party.setNumBracelets(party.getNumBracelets() + 1);
                                break;
                            //necklace
                            case 4:
                                //telling the user they found a necklace and increasing necklaces by 1
                                cout << "You find a Necklace!" << endl;
                                party.setNumNecklaces(party.getNumNecklaces() + 1);
                                break;
                            //ruby (most valuable)
                            case 5:
                                //telling the user they found a ruby and increasing rubies by 1
                                cout << "You find a Ruby!" << endl;
                                party.setNumRubies(party.getNumRubies() + 1);
                                break;
                        }
                    }
                    //find a monster case
                    else if (rand1 > 3 && rand1 <= 5)
                    {
                        rand1 = rand() % 3 + 1;
                        //grabbing a monster
                        for (int i = 0; i < party.getMonsterSize(); i++)
                        {
                            count = 1;
                            //guarenteeing that i only grab one monster wiht checking if rand1 is equal to count
                            //this also randomizes which monster in the group will be chosen
                            //this if else statemenmt basically just checks if the monsters level is equal to the amount of rooms explored 
                            //then checks if the random number between 1 and 3 is equal to the count
                            //if not it increases the count 
                            if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored() && count == rand1)
                            {
                                position = i;
                            }
                            else if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored())
                            {
                                count++;
                            }
                        }

                        //telling the user what monster they are about to face in combat
                        cout << "You have encountered a " << party.getMonsterAt(position).getName() << "!" << endl;

                        //calling the combat function 
                        combat = combatCalculations(party, position);

                        //checking if the function returned a number greater than 0 (ie the user won)
                        if (combat > 0)
                        {
                            //calculating gold dropped and ingredients dropped
                            //telling the user they have won the day and what they have gained from winning
                            //increasing gold and ingredients 
                            gold_dropped = party.getMonsterAt(position).getGoldDropped();
                            ingredients_dropped = party.getMonsterAt(position).getIngredientsDropped();
                            cout << "Victory!" << endl;
                            cout << "Gained: " << gold_dropped << " gold, " << ingredients_dropped << " ingredients!" << endl;
                            party.setGold(party.getGold() + gold_dropped);
                            party.setFood(party.getFood() + ingredients_dropped);

                            //I have my monsters having a chance to drop treasure, a function in the monster class
                            //calculates the chances of the monster dropping a treasure and returns a bool
                            treasure_drop = party.getMonsterAt(position).treasureDropBool();
                            //if the monster does drop a treasure
                            if (treasure_drop)
                            {
                                //getting a random number to check what treasure they will drop
                                rand1 = rand() % 10 + 1;

                                //monster drops a ruby
                                if (rand1 >= 1 && rand1 < 3)
                                {
                                    cout << "You have found a Ruby on the monsters corpse!" << endl;
                                    party.setNumRubies(party.getNumRubies() + 1);
                                }
                                //monster drops a necklace
                                else if (rand1 >= 3 && rand1 < 5)
                                {
                                    cout << "You have found a Necklace on the monsters corpse!" << endl;
                                    party.setNumNecklaces(party.getNumNecklaces() + 1);
                                }
                                //monster drops a bracelet
                                else if (rand1 >= 5 && rand1 < 7)
                                {
                                    cout << "You have found a Bracelet on the monsters corpse!" << endl;
                                    party.setNumBracelets(party.getNumBracelets() + 1);
                                }
                                //monster drops celestine
                                else if (rand1 >= 7 && rand1 < 9)
                                {
                                    cout << "You have found Celestine on the monsters corpse!" << endl;
                                    party.setNumCelestine(party.getNumCelestine() + 1);
                                }
                                //monster drops a garnet
                                else if (rand1 >= 9 && rand1 <= 10)
                                {
                                    cout << "You have found a Garnet on the monsters corpse!" << endl;
                                    party.setNumGarnet(party.getNumGarnet() + 1);
                                }
                            }
                        }
                        //the user loses combat with the monster   
                        else if (combat <= 0)
                        {
                            //calculating the amount of gold and ingredients the user loses
                            //telling the user how much they lose and that they lost in the first place
                            //decreasing food and ingredients 
                            ingredients_dropped = rand() % 30 + 1;
                            gold_dropped = party.getGold() / 4;
                            cout << "Defeat!" << endl;
                            cout << "You have lost: " << gold_dropped << " gold and " << ingredients_dropped << " ingredients." <<  endl;
                            party.setGold(gold_dropped);
                            party.setFood(party.getFood() - ingredients_dropped);

                            //for loop to go through the party array to calculate if any of the party members died
                            for (int i = 0; i < party.getPartyStored(); i++)
                            {
                                //getting a number between 1 and 100
                                rand1 = rand() % 100 + 1;

                                //if the party member is wearing armor, which reduces the members chances of dying
                                //checking if the party member has armor by essentially checking if the amount of party stored
                                //is equal to or greater than the amount of armor the party has
                                if (i <= party.getArmor())
                                {
                                    //5% chance of user dying with armor
                                    //the party member dies if the random number is 5 or less (5% chance)
                                    if (rand1 <= 5)
                                    {
                                        //telling the user which party member died
                                        cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                        //removing the party member
                                        party.removePartyMemberAt(i);
                                    }
                                }
                                //the party member does not have armor 
                                else if (i > party.getArmor())
                                {
                                    //party members without armor have a 10% chance of dying 
                                    //so if the random number is less than or equal to 10 (10% chance)
                                    if (rand1 <= 10)
                                    {
                                        //telling the user what party member died
                                        cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                        //removing the party member
                                        party.removePartyMemberAt(i);
                                    }
                                }
                            }

                            //checking if all the party is dead (no more party members are stored)
                            if (party.getPartyStored() == 0)
                            {
                                //printing the game over message and exiting the program
                                printGameOver();

                                //calling the function that will write the users score to an external file called "Score.txt"
                                //and getting the bool from the function which tells if it was written or not
                                victory = writeScore(party, player, "Defeat");

                                //telling the user if their score successfully written to the file or not 
                                if (victory)
                                {
                                    cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                                }
                                else
                                {
                                    cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                                }

                                return 0;
                            }
                        }

                        //setting position to 0 for the next inevitable run through of this function 
                        position = 0;
                    }

                    //exploring the space regardless of the outcome of combat
                    map.exploreSpace(map.getPlayerCol(), map.getPlayerRow());
                }
                
                //for loop to go through the party array
                for (int i = 0; i < party.getPartyStored(); i++)
                {
                    //getting a random number between 1 and 10
                    rand1 = rand() % 10 + 1;

                    //if the random number is 5 or less (50%), then hunger decreases
                    if (rand1 <= 5)
                    {
                        //decreasing hunger by 1 of the party member
                        party.setPartyMemberHunger(i, party.getPartyMemberAt(i).getHunger() - 1);

                        //checking if that party members hunger is now 0
                        if (party.getPartyMemberAt(i).getHunger() == 0)
                        {
                            //telling the user the member has died of hunger
                            cout << party.getPartyMemberAt(i).getName() << " has died from hunger!" << endl;

                            //removing that party member
                            party.removePartyMemberAt(i);
                        }
                    }
                }

                //checking if all the party members are dead
                //this is just for safety and for the victory then misfortune case
                //ie checking if the misfortune after a victory in combat killed the whole party
                //ie if party stored is 0
                if (party.getPartyStored() == 0)
                {
                    //printing the game over message and exiting the program
                    printGameOver();

                    //calling the function that will write the users score to an external file called "Score.txt"
                    //and getting the bool from the function which tells if it was written or not
                    victory = writeScore(party, player, "Defeat");

                    //telling the user if their score successfully written to the file or not 
                    if (victory)
                    {
                        cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                    }
                    else
                    {
                        cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                    }

                    return 0;
                }
                break;
            //fighting a random monster
            case 3:
                rand1 = rand() % 3 + 1;
                //grabbing a monster
                for (int i = 0; i < party.getMonsterSize(); i++)
                {
                    count = 1;
                    //guarenteeing that i only grab one monster wiht checking if rand1 is equal to count
                    //this also randomizes which monster in the group will be chosen
                    //this if else statemenmt basically just checks if the monsters level is equal to the amount of rooms explored 
                    //then checks if the random number between 1 and 3 is equal to the count
                    //if not it increases the count 
                    if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored() && rand1 == count)
                    {
                        position = i;
                    }
                    else if (party.getMonsterAt(i).getLevel() == party.getRoomsExplored())
                    {
                        count++;
                    }
                }

                //telling the user what monster they are about to face in combat
                cout << "You have encountered a " << party.getMonsterAt(position).getName() << "!" << endl;

                //calling the combat function 
                combat = combatCalculations(party, position);

                //checking if the function returned a number greater than 0 (ie the user won)
                if (combat > 0)
                {
                    //calculating gold dropped and ingredients dropped
                    //telling the user they have won the day and what they have gained from winning
                    //increasing gold and ingredients 
                    gold_dropped = party.getMonsterAt(position).getGoldDropped();
                    ingredients_dropped = party.getMonsterAt(position).getIngredientsDropped();
                    cout << "Victory!" << endl;
                    cout << "Gained: " << gold_dropped << " gold, " << ingredients_dropped << " ingredients!" << endl;
                    party.setGold(party.getGold() + gold_dropped);
                    party.setFood(party.getFood() + ingredients_dropped);

                    //I have my monsters having a chance to drop treasure, a function in the monster class
                    //calculates the chances of the monster dropping a treasure and returns a bool
                    treasure_drop = party.getMonsterAt(position).treasureDropBool();
                    //if the monster does drop a treasure
                    if (treasure_drop)
                    {
                        //getting a random number to check what treasure they will drop
                        rand1 = rand() % 10 + 1;

                        //monster drops a ruby
                        if (rand1 >= 1 && rand1 < 3)
                        {
                            cout << "You have found a Ruby on the monsters corpse!" << endl;
                            party.setNumRubies(party.getNumRubies() + 1);
                        }
                        //monster drops a necklace
                        else if (rand1 >= 3 && rand1 < 5)
                        {
                            cout << "You have found a Necklace on the monsters corpse!" << endl;
                            party.setNumNecklaces(party.getNumNecklaces() + 1);
                        }
                        //monster drops a bracelet
                        else if (rand1 >= 5 && rand1 < 7)
                        {
                            cout << "You have found a Bracelet on the monsters corpse!" << endl;
                            party.setNumBracelets(party.getNumBracelets() + 1);
                        }
                        //monster drops celestine
                        else if (rand1 >= 7 && rand1 < 9)
                        {
                            cout << "You have found Celestine on the monsters corpse!" << endl;
                            party.setNumCelestine(party.getNumCelestine() + 1);
                        }
                        //monster drops a garnet
                        else if (rand1 >= 9 && rand1 <= 10)
                        {
                            cout << "You have found a Garnet on the monsters corpse!" << endl;
                            party.setNumGarnet(party.getNumGarnet() + 1);
                        }
                    }
                }
                //the user loses combat with the monster   
                else if (combat <= 0)
                {
                    //calculating the amount of gold and ingredients the user loses
                    //telling the user how much they lose and that they lost in the first place
                    //decreasing food and ingredients 
                    ingredients_dropped = rand() % 30 + 1;
                    gold_dropped = party.getGold() / 4;
                    cout << "Defeat!" << endl;
                    cout << "You have lost: " << gold_dropped << " gold and " << ingredients_dropped << " ingredients." <<  endl;
                    party.setGold(gold_dropped);
                    party.setFood(party.getFood() - ingredients_dropped);

                    //for loop to go through the party array to calculate if any of the party members died
                    for (int i = 0; i < party.getPartyStored(); i++)
                    {
                        //getting a number between 1 and 100
                        rand1 = rand() % 100 + 1;

                        //if the party member is wearing armor, which reduces the members chances of dying
                        //checking if the party member has armor by essentially checking if the amount of party stored
                        //is equal to or greater than the amount of armor the party has
                        if (i <= party.getArmor())
                        {
                            //5% chance of user dying with armor
                            //the party member dies if the random number is 5 or less (5% chance)
                            if (rand1 <= 5)
                            {
                                //telling the user which party member died
                                cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                //removing the party member
                                party.removePartyMemberAt(i);
                            }
                        }
                        //the party member does not have armor 
                        else if (i > party.getArmor())
                        {
                            //party members without armor have a 10% chance of dying 
                            //so if the random number is less than or equal to 10 (10% chance)
                            if (rand1 <= 10)
                            {
                                //telling the user what party member died
                                cout << party.getPartyMemberAt(i).getName() << " has died from their wounds!" << endl;

                                //removing the party member
                                party.removePartyMemberAt(i);
                            }
                        }
                    }

                    //checking if all the party is dead (no more party members are stored)
                    if (party.getPartyStored() == 0)
                    {
                        //printing the game over message and exiting the program
                        printGameOver();

                        //calling the function that will write the users score to an external file called "Score.txt"
                        //and getting the bool from the function which tells if it was written or not
                        victory = writeScore(party, player, "Defeat");

                        //telling the user if their score successfully written to the file or not 
                        if (victory)
                        {
                            cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                        }
                        else
                        {
                            cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                        }

                        return 0;
                    }
                }

                //for loop to go through the party array
                for (int i = 0; i < party.getPartyStored(); i++)
                {
                    //getting a random number between 1 and 10
                    rand1 = rand() % 10 + 1;

                    //if the random number is 5 or less (50%), then hunger decreases
                    if (rand1 <= 5)
                    {
                        //decreasing hunger by 1 of the party member
                        party.setPartyMemberHunger(i, party.getPartyMemberAt(i).getHunger() - 1);

                        //checking if that party members hunger is now 0
                        if (party.getPartyMemberAt(i).getHunger() == 0)
                        {
                            //telling the user the member has died of hunger
                            cout << party.getPartyMemberAt(i).getName() << " has died from hunger!" << endl;

                            //removing that party member
                            party.removePartyMemberAt(i);
                        }
                    }
                }

                //checking if all the party is dead (no more party members are stored)
                if (party.getPartyStored() == 0)
                {
                    //printing the game over message and exiting the program
                    printGameOver();

                    //calling the function that will write the users score to an external file called "Score.txt"
                    //and getting the bool from the function which tells if it was written or not
                    victory = writeScore(party, player, "Defeat");

                    //telling the user if their score successfully written to the file or not 
                    if (victory)
                    {
                        cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                    }
                    else
                    {
                        cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                    }

                    return 0;
                }

                //setting position to 0 for the next inevitable run through of this function 
                position = 0;
                break;
            //cooking a meal
            case 4:
                //checking if the user has cookware or not
                //they cannot cook without cookware, so I do not let them into the menu without cookware
                if (party.getCookwareSize() > 0)
                {
                    //making sure the user enters a letter that is actually a option 
                    //(P, F, or C)
                    //also making sure the user owns that piece of cookware with the search cookware for function 
                    do
                    {
                        //outputting what the user is about to do and how much cookware they have
                        //using getline becasue it is possible the user may enter the full name
                        cout << "You have decided to sit down and cook a meal, choose your cookware." << endl;
                        party.printCookware();
                        cout << "Chance of breaking: (P) Ceramic Pot 25% | (F) Frying Pan 10% | (C) Cauldron 2%" << endl;
                        getline(cin, user_ans_string);

                        //only using toupper on the first character of the string becasue the string should only be one character 
                        //so it does not matter if the rest of the string is lower, because the string should not be longer than 1 character
                        user_ans_string[0] = toupper(user_ans_string[0]);
                    }
                    while (user_ans_string != "P" && user_ans_string != "F" && user_ans_string != "C" || party.searchCookwareFor(user_ans_string) == -1);

                    //making sure the users answer is not less than 0 and is not greater than the amount of food they own
                    //they can exit this menu by entering 0
                    do
                    {
                        cout << "How much would you like to cook? (" << party.getFood() << " kg of food on hand)" << endl;
                        cout << "1:1 of kg of food to hunger restored." << endl;
                        cin >> user_ans;
                    }
                    while (user_ans < 0 || user_ans > party.getFood());

                    //calling the member function that checks the cookware to see if it breaks
                    //returns true if the cookware breaks, false if it does not
                    //do not need to check the string, becasue it was checked beforehand
                    breakage = party.cookwareBreakBool(user_ans_string);

                    //checking if the cookware broke
                    if (breakage)
                    {
                        //cookware breaks
                        //letting the user know the cookware has broken and that they have lost all their food
                        cout << "Your cookware has broken and spilled your food everywhere!" << endl;
                        cout << "The food is ruined, is it time to cry over spilled milk?" << endl;

                        //searching the cookware vector for the string (which i verified previously)
                        //then that search cookware for member function returns the position of the cookware passed into it
                        //removing the cookware at the position returned by the search cookware for member function 
                        //reducing the users food by thye amount of food they wanted to cook (but did not get to cook)
                        party.removeCookwareAt(party.searchCookwareFor(user_ans_string));
                        party.setFood(party.getFood() - user_ans);
                    }
                    else
                    {
                        //telling the user they successfully cooked a meal and everyones hunger increased
                        cout << "You have cooked a delicous meal! Everyone in your party has been fed!" << endl;

                        //a for loop to go through the user array
                        //this for loop goes through the party array and increases all alive party members hunger by the amount of food cooked
                        for (int i = 0; i < party.getPartyStored(); i++)
                        {
                            party.setPartyMemberHunger(i, party.getPartyMemberAt(i).getHunger() + user_ans);
                        }
                    }
                    //printing the party and printing the amount of food the user has leftover after cooking 
                    party.printParty();
                    cout << "Food: " << party.getFood() << endl;
                }
                else
                {
                    //telling the user that they do not have any cookware and that they cannot cook without cookware
                    cout << "You do not have any cookware!" << endl;
                    cout << "Kind of hard to cook without cookware." << endl;
                    cout << "And do not even think of using your hands!" << endl;
                }
                break;
            //giving up
            case 5:
                //telling the user they gave up and insulting them
                cout << "Well then 'brave' adventurer, you were given a grand task and you have decided to flee from it." << endl;
                cout << "You will probabaly live out the rest of your days peacfully as a milk farmer or something, good for you." << endl;
                cout << "Now get out of my dungeon and out of my sight!" << endl;
                cout << "---------------------------" << endl;
                cout << "|\tGAME OVER\t|" << endl;
                cout << "---------------------------" << endl;

                //calling the function that will write the users score to an external file called "Score.txt"
                //and getting the bool from the function which tells if it was written or not
                victory = writeScore(party, player, "Chickened Out");

                //telling the user if their score successfully written to the file or not 
                if (victory)
                {
                    cout << "Your score has successfully been written to 'Score.txt', go check it out!" << endl;
                }
                else
                {
                    cout << "There was an error writing your score to 'Score.txt', sorry about that!" << endl;
                }
                break;
            //invalid input
            default:
                //telling the user it was invalid input
                cout << "That was not an option, please try again" << endl;
                break;
        }
    }

    return 0;
}

/*
parameters: party, player, and success party and player becasue classes are not pass by reference and success so it can write if the user succeeded or failed
make a ifstream variable 
open the file to be written to in append mode 
check if the file opened properly first 
if it did write the users stats to the file, print the users stats, and return true
void functions cannot be written into a file
had to remake some functions becasue all of my party print functions were void
if the file did not open properly return false
*/
bool writeScore(Party party, Player player, string success)
{
    //creating the writing stream variable
    ofstream fon;

    //opening "Score.txt" in append mode 
    fon.open("Score.txt", ios::app);

    //checking if the file opened properly 
    if (fon.is_open())
    {
        //writing all the users statistics from the game with a new line at the top and the bottom to "Score.txt"
        fon << endl;
        fon << success << endl;
        fon << "---------------------------" << endl;
        fon << "|\tStatus\t\t|" << endl;
        fon << "---------------------------" << endl;
        fon << "| Rooms Cleared: " << party.getRoomsExplored() << " | Keys: " << party.getKeys() << " | Wizard Anger: " << party.getWizardAnger() << endl;
        fon << "---------------------------" << endl;
        fon << "|\tInventory\t|" << endl;
        fon << "---------------------------" << endl;
        fon << "|    Gold     | " << party.getGold() << endl;
        fon << "| Ingredients | " << party.getFood() << endl;
        fon << "|   Cookware  | ";
        for (int i = 0; i < party.getCookwareSize() - 1; i++)
        {
            fon << party.getCookwareAt(i) << " | ";
        }
        fon << endl;
        fon << "|   Weapons   | C: " << party.getNumClubs() << " S: " << party.getNumSpears() << " R: " << party.getNumRapiers() << " B: " << party.getNumBattleaxes() << " L: " << party.getNumLongswords() << endl;
        fon << "|    Armor    | " << party.getArmor() << endl;
        fon << "|  Treasures  | R: " << party.getNumRubies() << " N: " << party.getNumNecklaces() << " B: " << party.getNumBracelets() << " C: " << party.getNumCelestine() << " G: " << party.getNumGarnet() << endl;
        fon << "---------------------------" << endl;
        fon << "|\tParty\t\t|" << endl;
        fon << "---------------------------" << endl;
        fon << player.getName() << endl;
        for (int i = 0; i < party.getPartyStored() - 1; i++)
        {
            fon << "| " << party.getPartyMemberAt(i).getName() << " | Fullness: " << party.getPartyMemberAt(i).getHunger() << endl;
        }
        fon << endl;

        //closing the file 
        fon.close();

        //outputting all the users statistics from the game with a new line at the top and the bottom
        cout << endl;
        cout << success << endl;
        cout << "---------------------------" << endl;
        cout << "|\tStatus\t\t|" << endl;
        cout << "---------------------------" << endl;
        cout << "| Rooms Cleared: " << party.getRoomsExplored() << " | Keys: " << party.getKeys() << " | Wizard Anger: " << party.getWizardAnger() << endl;
        cout << "---------------------------" << endl;
        cout << "|\tInventory\t|" << endl;
        cout << "---------------------------" << endl;
        cout << "|    Gold     | " << party.getGold() << endl;
        cout << "| Ingredients | " << party.getFood() << endl;
        cout << "|   Cookware  | ";
        for (int i = 0; i < party.getCookwareSize() - 1; i++)
        {
            cout << party.getCookwareAt(i) << " | ";
        }
        cout << endl;
        cout << "|   Weapons   | C: " << party.getNumClubs() << " S: " << party.getNumSpears() << " R: " << party.getNumRapiers() << " B: " << party.getNumBattleaxes() << " L: " << party.getNumLongswords() << endl;
        cout << "|    Armor    | " << party.getArmor() << endl;
        cout << "|  Treasures  | R: " << party.getNumRubies() << " N: " << party.getNumNecklaces() << " B: " << party.getNumBracelets() << " C: " << party.getNumCelestine() << " G: " << party.getNumGarnet() << endl;
        cout << "---------------------------" << endl;
        cout << "|\tParty\t\t|" << endl;
        cout << "---------------------------" << endl;
        cout << player.getName() << endl;
        for (int i = 0; i < party.getPartyStored() - 1; i++)
        {
            cout << "| " << party.getPartyMemberAt(i).getName() << " | Fullness: " << party.getPartyMemberAt(i).getHunger() << endl;
        }
        cout << endl;

        //returning true if it successfully read the file 
        return true;
    }
    else
    {
        //closing the file
        fon.close();

        //returning false if the file failed to open
        return false;
    }

    fon.close();
}

/*
parameters: party and position becasue classes are not pass by reference and position for what monster was encountered
create 7 integer variables and set all of them to 0
these vraiables are named after the variables outlined in the write up to reduce confusion regarding the function
assign the two random numbers a number between 1 and 6 first
check if the party has unique weapons for every character by checking if every weapon is greater than 1
if every party member has a unique weapon, set d to 4
since there are only 5 party members, each weapon should not be greater than 1 if every party member has a unique weapon
set a to the amount of armor the party has
set c to the monsters level
set w to the total amount of weapons times 5 + number of rapiers times 1 + number of battle axes times 2 + number of longsowrds times 3
set the return value to the first random number times w + d - the second random number times c divided by a
return return value
*/
int combatCalculations(Party party, int position)
{
    //using the same letters used in the write up for my readability
    int w = 0, d = 0, a = 0, c = 0, rand1 = 0, rand2 = 0, return_value = 0;
    
    //setting the two random numbers first
    rand1 = rand() % 6 + 1;
    rand2 = rand() % 6 + 1;

    //checking if all the party members have unique weapons by making sure no weapon is greater than 1
    //because you can only own 5 weapons, so every weapon should be 1 or 0 if every member has a unique weapon
    if (party.getNumClubs() > 1 || party.getNumSpears() > 1 || party.getNumRapiers() > 1 || party.getNumBattleaxes() > 1 || party.getNumLongswords() > 1)
    {
        
    }
    else
    {
        //setting d to 4 if every party member has a unique weapon
        d = 4;
    }

    //setting a to the amount of armor the party has
    a = party.getArmor();

    //setting c to the level of the monster encountered
    c = party.getMonsterAt(position).getLevel();

    //getting the value of w with the weapons the party has
    w = 5 * (party.getWeaponsTotal()) + 1 * (party.getNumRapiers()) + 2 * (party.getNumBattleaxes()) + 3 * (party.getNumLongswords());

    //doing the overall calculation with the random numbers
    return_value = (rand1 * w + d) - (rand2 * c)/(a);

    //returning the value of the combat formula
    return return_value;
}

/*
parameter: party becasue classes are not pass by reference and this function needs to make changes to the party
get a random number between 1 and 10 to act as a percentage calculator 
10% chance of a party member dying
    getting a random number between 0 and the amount of party stored 
    removing the party member at that random number
20% chance of the party being robbed and losing a piece of cookware, armor, or food
    1 in 3 chance of losing food
    1 in 3 chance of losing armor
    1 in 3 chance of losing a piece of cookware
        I find a piece of cookware by searching the cookware vector for the random cookware (1 n 3 chance for each cookware) 
        then that function returns the position of that cookware
        then if i find that cookware within the vector (ie the player owns that cookware) i pass that returned position to the cooware remove function which removes the 
        cookware at that position and moves all other cookware up one posityion and removes the cookware in the last position 
10% chance of losing a weapon or armor
    then a 1 in 6 chance for armor or weapons to be lost
    simply set the number of that weapon or armor its current value minues 1
    then checking if subtracting 1 set it to a negative 
    if it was set to a negative number, setting it to 0 rather than a negative
10% chance of a party member dying, but in a different way than the first
    getting a random number between 0 and the amount of party stored 
    removing the party member at that random number
20% chance of all party members losing 10 hunger
    using a for loop that goes through all alive party members and reduces their hunger by 10
    going through the alive party members by making a for loop that stops whenh i < party_stored
    then checking if that set their hunger to 0 or less and then removing that party member
10% chance of nothing happening 
returning the party
must set this function equal to the original party so the old party is updated 
*/
Party misfortuneCalc(Party party)
{
    int rand_num = 0, position = 0;

    //getting a random number for which misfortune the party will encounter
    rand_num = rand() % 10 + 1;

    //party member dies
    if (rand_num == 1)
    {
        //getting a random number between 0 and the amount of party stored - 1
        //so if there are 3 party members stored, this number will be between 0 and 2
        rand_num = rand() % party.getPartyStored();

        //telling the user which party member died and how they died 
        cout << party.getPartyMemberAt(rand_num).getName() << " has perished from a trap!" << endl;

        //removing the party member 
        party.removePartyMemberAt(rand_num);
    }
    //party is robbed and loses a random item
    else if (rand_num > 1 && rand_num <= 4)
    {
        //getting a random number on what the party will lose 
        rand_num = rand() % 3 + 1;

        switch(rand_num)
        {
            //party loses food 
            case 1:
                //telling the user what the user has lost and decreasing the amount of food the user has
                cout << "You are robbed and lose 10 kg of ingredients!" << endl;
                party.setFood(party.getFood() - 10);
                //checking if the food is negative, if the food is negative then food is just set to 0
                if (party.getFood() < 0)
                {
                    party.setFood(0);
                }
                break;
            //party loses one piece of armor
            case 2:
                //telling the user what the user has lost and decreasing the amount of armor they own
                cout << "You are robbed and lose one piece of armor!" << endl;
                party.setArmor(party.getArmor() - 1);
                //checking if the armor is negative, and if it is setting it to 0 rather than negative
                if (party.getArmor() < 0)
                {
                    party.setArmor(0);
                }
                break;
            //party loses a random cookware
            case 3:
                //getting a random number for which cookware they will lose
                rand_num = rand() % 3 + 1;
                switch (rand_num)
                {
                    case 1:
                        //telling the user what they have lost
                        cout << "You are robbed and lose a frying pan!" << endl;
                        //searching the cookware vector for the F that means frying pan
                        //if this function cannot find what is passed in, it returns a -1
                        //if it can find the thing passed in, it returns its position in the vector
                        position = party.searchCookwareFor("F");
                        //checking if the user owns a frying pan, if they do not it will be a -1
                        //if they do own a frying pan the position will be anything but a negative number
                        //so it removes the thing at that position in the vector 
                        //becasue the thing at that position is what was passed into searchCookwareFor()
                        if (position != -1)
                        {
                            party.removeCookwareAt(position);
                        }
                        break;
                    case 2:
                        //telling the user what they have lost
                        cout << "You are robbed and lose a cauldron!" << endl;
                        //searching the cookware vector for the C that means cauldron
                        //if this function cannot find what is passed in, it returns a -1
                        //if it can find the thing passed in, it returns its position in the vector
                        position = party.searchCookwareFor("C");
                        //checking if the user owns a cauldron, if they do not it will be a -1
                        //if they do own a cauldron the position will be anything but a negative number
                        //so it removes the thing at that position in the vector 
                        //becasue the thing at that position is what was passed into searchCookwareFor()
                        if (position != -1)
                        {
                            party.removeCookwareAt(position);
                        }
                        break;
                    case 3:
                        //telling the user what they have lost
                        cout << "You are robbed and lose a ceramic pot!" << endl;
                        //searching the cookware vector for the P that means ceramic pot
                        //if this function cannot find what is passed in, it returns a -1
                        //if it can find the thing passed in, it returns its position in the vector
                        position = party.searchCookwareFor("P");
                        //checking if the user owns a ceramic pot, if they do not it will be a -1
                        //if they do own a ceramic pot the position will be anything but a negative number
                        //so it removes the thing at that position in the vector 
                        //becasue the thing at that position is what was passed into searchCookwareFor()
                        if (position != -1)
                        {
                            party.removeCookwareAt(position);
                        }
                        break;
                }
                break;
        }
    }
    //party loses random armor/item
    else if (rand_num == 5)
    {
        //getting a random number between 6 and 1 for what the player will lose (armor or weapon)
        rand_num = rand() % 6 + 1;

        switch(rand_num)
        {
            //player loses a piece of armor
            case 1:
                //telling the player they lost a piece of armor 
                //decreasing armor by 1
                //checking if armor is less than 1 and if it is setting armor to 0 instead of a negative number
                cout << "One of your armor pieces is eaten by rust!" << endl;
                party.setArmor(party.getArmor() - 1);
                if (party.getArmor() < 0)
                {
                    party.setArmor(0);
                }
                break;
            //player loses a stone club
            case 2:
                //telling the player they lost a stone club
                //decreasing the number of stone clubs by 1
                //checking if the number of stone clubs is less than 1 and if it is setting stone clubs to 0 instead of a negative number
                cout << "One of your stone clubs crumbles to dust!" << endl;
                party.setNumClub(party.getNumClubs() - 1);
                if (party.getNumClubs() < 0)
                {
                    party.setNumClub(0);
                }
                break;
            //player loses a iron spear
            case 3:
                //telling the player they lost a iron spear
                //decreasing the number of iron spears by 1
                //checking if the number of iron spears is less than 1 and if it is setting iron spears to 0 instead of a negative number
                cout << "One of your iron spears crumbles to dust!" << endl;
                party.setNumSpear(party.getNumSpears() - 1);
                if (party.getNumSpears() < 0)
                {
                    party.setNumSpear(0);
                }
                break;
            //player loses a rapier
            case 4:
                //telling the player they lost a rapier 
                //decreasing the number of rapiers by 1
                //checking if the number of rapiers is less than 1 and if it is setting rapiers to 0 instead of a negative number
                cout << "One of your rapiers crumbles to dust!" << endl;
                party.setNumRapier(party.getNumRapiers() - 1);
                if (party.getNumRapiers() < 0)
                {
                    party.setNumRapier(0);
                }
                break;
            //player loses a battle-axe
            case 5:
                //telling the player they lost a battle-axe
                //decreasing the number of battle-axes by 1
                //checking if the number of battle-axes is less than 1 and if it is setting battle-axes to 0 instead of a negative number
                cout << "One of your battle-axes crumbles to dust!" << endl;
                party.setNumBattleaxe(party.getNumBattleaxes() - 1);
                if (party.getNumBattleaxes() < 0)
                {
                    party.setNumBattleaxe(0);
                }
                break;
            //player loses a longsword
            case 6:
                //telling the player they lost a longsowrd 
                //decreasing the number of longswords by 1
                //checking if the number of longswords is less than 1 and if it is setting longsowrds to 0 instead of a negative number
                cout << "One of your longswords crumbles to dust!" << endl;
                party.setNumLongsword(party.getNumLongswords() - 1);
                if (party.getNumLongswords() < 0)
                {
                    party.setNumLongsword(0);
                }
                break;
        }
    }
    //party member bravely sacrifices self to keep trap locked
    //ie a party member is lost
    //party member dies
    else if (rand_num == 6)
    {
        //choosing a random number between 0 and the amount of party stored - 1
        //so if party stored is 4, it will produce a number between 0 and 3
        rand_num = rand() % party.getPartyStored();

        //telling the user which party member died 
        cout << party.getPartyMemberAt(rand_num).getName() << " has stayed behind to keep a trap from triggering!" << endl;

        //removing the party member
        party.removePartyMemberAt(rand_num);
    }
    //all party members lose 10 hunger 
    else if (rand_num > 6 && rand_num <= 9)
    {
        //telling the user what has happened and the consequences 
        cout << "You get stuck in a pit for about an hour and all party members lose 10 hunger!" << endl;

        //going through the party array
        for (int i = 0; i < party.getPartyStored(); i++)
        {
            //setting the party members hunger to whatever their hunger was before - 10
            party.setPartyMemberHunger(i, party.getPartyMemberAt(i).getHunger() - 10);

            //checking if subtracting 10 put their hunger at or below 0
            if (party.getPartyMemberAt(i).getHunger() <= 0)
            {
                //telling the user the party member has starved to death while in the pit
                cout << party.getPartyMemberAt(i).getName() << " has starved to death in the pit!" << endl;

                //removing the party member
                party.removePartyMemberAt(i);
            }
        }
    }
    //you get incredibly lucky
    else if (rand_num == 10)
    {
        //telling the user nothing happens and that they are lucky for surviving 
        cout << "You wait for a misfortune, but nothing happens! You got lucky this time!" << endl;
    }

    //returning the party from this function because classes are not return by reference
    return party;
}

/*
simply printing a broad game over message 
*/
void printGameOver()
{
    //printing the game over message
    //this function is just so i do not have to retype this function over and over
    cout << "All of your party is dead, well done." << endl;
    cout << "You have failed your quest and must return to your backwoods village in shame." << endl;
    cout << "Goodbye now!" << endl;
    cout << "---------------------------" << endl;
    cout << "|\tGAME OVER\t|" << endl;
    cout << "---------------------------" << endl;
}

/*
make integer variables rand_num, losses, and user_ans and set them to 0
inform the user what has happened and the rules of the game they are about to play
make a overall do while loop that will continue while losses is less than 3
ask the user to input what thing they would like to play and use a do while loop to verify the users input
assign each thing a unimportant number, boulder = 1, parchment = 2, and shears = 3
set rand_num to a random number between 1 and 3
use the numbers assigned earlier to use this random number to assign what the computer will throw
check if the user won by using a if statement to check every win condition, every loss condition, anbd a tie condition 
if the user wins, (ie a win condtion is met) immediatley return true
if the user losses, (ie a lose condition is met) increases losses by 1 and continue the function 
if the tie condition is met, (ie the users answer and the door answer is equal) print a message informing the user it was a tie
return false at the end of the function becasue that means losses has reached 3 and the user has lost
*/
bool rockPaperScissors()
{
    //this function will return true if the user wins and false if the door wins (user loses)
    int rand_num = 0, losses = 0, user_ans = 0;

    //telling the user what has happened and what the rules are 
    //letting the user know what the consequences of losing to the door are
    cout << "You did not have a key so now you have been trapped in a door puzzle!" << endl;
    cout << "You must now play Boulder Parchment Shears with the door to pass!" << endl;
    cout << "Boulder beats Shears, Parchment beats Boulder, Shears beat Parchment." << endl;
    cout << "If you lose to the door 3 times, a party member will be randomly killed, be warned!" << endl;

    //overall do while loop to check how many losses the user is at
    do
    {
        //a do while loop to make sure the user is entering 1 2 or 3
        do
        {
            cout << "Pick a thing to use" << endl;
            cout << "1. Boulder" << endl << "2. Parchment" << endl << "3. Shears" << endl;
            cin >> user_ans;
        }
        while (user_ans < 1 || user_ans > 3);

        //selecting what thing the door will throw 
        rand_num = rand() % 3 + 1;

        //telling the user what thing the door has thrown so the user will also know if they won or lost
        cout << "The door has selected ";
        switch (rand_num)
        {
            case 1:
                cout << "Boulder!" << endl;
                break;
            case 2:
                cout << "Parchment!" << endl;
                break;
            case 3: 
                cout << "Shears!" << endl;
                break;
        }

        //boulder (1) beats shears (3), parchment (2) beats boulder (1), shears (3) beats parchment (2)
        if ((user_ans == 1 && rand_num == 3) || (user_ans == 2 && rand_num == 1) || (user_ans == 3 && rand_num == 2))
        {
            //immediatley exiting and returning true becasue the user only needs to win once
            return true;
        }
        //boulder (1) loses to parchment (2), parchment (2) loses to shears (3), shears(3) loses to boulder (1)
        else if ((user_ans == 1 && rand_num == 2) || (user_ans == 2 && rand_num == 3) || (user_ans == 3 && rand_num == 1))
        {
            //increasing losses by 1 and informing the user how many losses they are at and how many until the lose completely
            losses++;
            cout << "That is " << losses << " losses... " << 3 - losses << " more until total defeat." << endl;
        }
        //user and door throw same thing
        else if (user_ans == rand_num)
        {
            //a tie means nothing, user and door gain and lose nothing
            cout << "Tie, nothing happens." << endl;
        }
    }
    while (losses < 3);

    //if the user loses 3 times, the function will exit the do while loop and come down here to return false
    return false;
}

/*
get a random number between 1 and 5
each riddle has a 1 in 5 chance of coming up
make sure to make the users answer upper or lower so you do not have to check for case when checking the answer
use a for loop to go through every part of the string and make each part of the string equal to the lower or upper of itself 
ie user_ans[i] = tolower(user_ans[i])
then using an if statement, chec every possible answer to the riddle using or between the conditionals 
if the user got the right answer, return true
if the user got the wrong answer, return false
*/
bool merchantRiddles()
{
    //this function will return true if the user gets the riddle correct, and false if they do not
    int rand_num = 0;
    string user_ans;

    //getting a random number for which riddle will be used
    rand_num = rand() % 5 + 1;

    switch (rand_num)
    {
        //first riddle 
        case 1:
            //asking the riddle and getting the users answer with getline becasue its a string
            cout << "What has 4 legs in the morning, 2 legs during the day, and 3 legs in the evening?" << endl;
            getline(cin, user_ans);

            //a for loop to get the whole answer into lowercase
            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            //checking every possible answer i could think of 
            if (user_ans == "man" || user_ans == "human" || user_ans == "humans")
            {
                //user got it right
                return true;
            }
            else
            {
                //user got it wrong
                return false;
            }
            break;
        //riddle 2
        case 2:
            //asking the riddle and getting the users answer with getline becasue it is a string
            cout << "What gets bigger the more you take out of it?" << endl;
            getline(cin, user_ans);

            //a for loop to put the users answer into lowercase 
            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            //checking for every possible answer i could think of 
            if (user_ans == "a hole" || user_ans == "hole" || user_ans == "holes")
            {
                //user got it right
                return true;
            }
            else 
            {
                //user got it wrong 
                return false;
            }
            break;
        //riddle 3
        case 3:
            //asking the riddle and getting the users answer with getline becasue it is a string
            cout << "What is brown and sticky?" << endl;
            getline(cin, user_ans);

            //putting the users answer into lowercase 
            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            //checking every possible answer i could think of
            if (user_ans == "a stick" || user_ans == "stick" || user_ans == "sticks")
            {
                //user got it right 
                return true;
            }
            else 
            {
                //user got it wrong 
                return false;
            }
            break;
        //riddle 4
        case 4:
            //asking the riddle and getting the users answer with getline becasue it is a string
            cout << " What has lots of eyes, but cannot see?" << endl;
            getline(cin, user_ans);

            //putting the users answer into lowercase 
            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            //checking every possible answer i could think of
            if (user_ans == "a potato" || user_ans == "potato" || user_ans == "potatoes")
            {
                //user got it right 
                return true;
            }
            else
            {
                //user got it wrong 
                return false;
            }
            break;
        //riddle 5
        case 5:
            //asking the riddle and getting the users answer with getline becasue it is a string
            cout << "I do not know, what is the capital of Mexico? Google it even I do not care." << endl;
            getline(cin, user_ans);

            //putting the users answer into lowercase 
            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            //chjecking the users answer
            //only one this time becasue there is only one right answer
            if (user_ans == "mexico city")
            {
                //user got it right 
                return true;
            }
            else
            {
                //user got it wrong 
                return false;
            }
            break;
    }

    //giving the user the benefit of the doubt and returning true if the function managed to make it this far
    return true;
}

/*
parameters: party becasue classes are not pass by reference and this function makes changes to the party
make integer variables total, user_ans, amount_purchased, gold_spent, user_ans_sup, and total_sale, set everything to 0 other than user_ans which is set to -1
make a char variable called user_ans_char
make a overall do while loop that continues until the users answer is equal to 6
ie while (user_ans != 6)
output the party stats
output the main merchant menu with numbers next to each option so the user knows what to hit for each option 
ingredients (1)
    tell the user how much ingredients cost and ask how many they would like
    put this answer into amount purchased
    put this in a do while loop to verify they are entering a non-negative number
    calculate how much gold they are about to spend using the amount purchased and put that into gold_spent
    tell the user they are about to spend x gold and ask if this is okay
    put this answer into user_ans_char and verify it with another do while loop making sure the users answer is y or n
    if the user answered yes and has the funds
        increase food by the amount they purchased
        decrease the gold by gold spent
    if the user answered no
        just print something letting the user know they answered no
    if the user answered yes but does not have the money
        print something letting the user know they do not have the money
cookware (2)
    print a menu of the cookware with each cookwares break chance and cost and ask the user which they would like
    use a switch case to get which answer they put in with a default case if they input something not on the cookware menu
    ask how many they of that cookware would like
    put this answer into amount purchased
    put this in a do while loop to verify they are entering a non-negative number
    calculate how much gold they are about to spend using amount purchased and what they are buying and put that into gold_spent
    tell the user they are about to spend x gold and ask if this is okay
    put this answer into user_ans_char and verify it with another do while loop making sure the users answer is y or n
    if the user answered yes and has the funds
        use a for loop to add as many cookware as the user purchased 
        use the member function addCookware(char) and input the string of whatever the user purchased into the parentheses
        (P for ceramic pot, F for frying pan, C for cauldron)
        decrease gold by amount of gold spent
    if the user answered no
        just print something letting the user know they answered no
    if the user answered yes but does not have the money
        print something letting the user know they do not have the money
weapons (3)
    print a menu of the weapons with each weapons cost and ask the user which they would like
    use a switch case to get which answer they put in with a default case if they input something not on the weapon menu
    ask how many of that weapon they would like
    put this answer into amount purchased
    put this in a do while loop to verify they are entering a non-negative number and to verify that they are not purchasing more than 5 and that the party does not have more than 5
    (do this by adding || amount_purchased + party.getWeaponsTotal() > 5 that to the do while loop)
    calculate how much gold they are about to spend using amount purchased and what they are buying and put that into gold_spent
    tell the user they are about to spend x gold and ask if this is okay
    put this answer into user_ans_char and verify it with another do while loop making sure the users answer is y or n
    if the user answered yes and has the funds
        increase the weapon the user purchased by the amount they purhcased 
        increase weapons total by amount purchased
        decrease gold by gold spent
    if the user answered no
        just print something letting the user know they answered no
    if the user answered yes but does not have the money
        print something letting the user know they do not have the money
armor (4)
    tell the user how much iarmor sets cost and ask how many they would like
    put this answer into amount purchased
    put this in a do while loop to verify they are entering a non-negative number
    calculate how much gold they are about to spend using the amount purchased and put that into gold_spent
    tell the user they are about to spend x gold and ask if this is okay
    put this answer into user_ans_char and verify it with another do while loop making sure the users answer is y or n
    if the user answered yes and has the funds
        increase armor by the amount they purchased
        decrease the gold by gold spent
    if the user answered no
        just print something letting the user know they answered no
    if the user answered yes but does not have the money
        print something letting the user know they do not have the money
treasures (5)
    print the value of each treasure (how much each treasure sells for)
    print the amount of treasure the user has
    ask the user if the would like to sell all of their treasures
    put this answer into user_ans_char
    use a do while loop to verify this answer is y or n
    set total sale eqaual to the amount of treasure times its value plus every other treasure
    (treasure_amount * treasure_value) + (treasure2_amount * treasure2_value) + etc...
    ie total_sale = (party.getNumRubies() * 150) + (party.getNumNecklaces() * 100) + (party.getNumBracelets() * 50) + (party.getNumCelestine() * 25) + (party.getNumGarnet() * 5)
    if the user answered yes
        set every treasure amount to 0
        increase gold by total sale
    if the user answered no
        print something to let the user know they did not sell their treasures
quit (6)
    print something to let the user know they are exiting the merchant menu
    the do while will take care of exiting the actual menu
return party 
it is important to return party as this function makes changes to the party
it is also important in the main function to set party equal to this function, so the changes made in this function carry over to main
*/
Party merchantMenu(Party party)
{
    int total = 0, user_ans = -1, amount_purchased = 0, gold_spent = 0, user_ans_sup = 0, total_sale = 0;;
    char user_ans_char;

    do
    {
        //main menu
        //printing the parties stats 
        cout << "If you're looking to get supplies, you've come to the right place." << endl;
        cout << "I would be happy to part with some of my wares...for the proper price!" << endl;
        cout << "P.S. I'm not a scammer or sus. You  have no proof." << endl;
        cout << "---------------------------" << endl;
        cout << "|\tInventory\t|" << endl;
        cout << "---------------------------" << endl;
        cout << "|    Gold     | " << party.getGold() << endl;
        cout << "| Ingredients | " << party.getFood() << endl;
        party.printCookwareNumber();
        cout << endl;
        party.printWeaponNumber();
        cout << endl;
        cout << "|    Armor    | " << party.getArmor() << endl;
        party.printTreasureNumber();
        cout << endl;

        //printing the main menu
        cout << "Choose one of the following:" << endl;
        cout << "1. Ingredients: To make food, you have to cook raw ingredients." << endl;
        cout << "2. Cookware: You will need something to cook those ingredients." << endl;
        cout << "3. Weapons: It's dangerous to go alone, take this!" << endl;
        cout << "4. Armor: If you want to survive monster attacks, you will need some armor." << endl;
        cout << "5. Sell treasures: If you find anything shiny, I would be happy to take it off your hands." << endl;
        cout << "6. Leave: Make sure you get everything you need, I'm leaving after this sale!" << endl;
        cin >> user_ans;

        switch (user_ans)
        {
            //food ingredients case
            case 1:
                do
                {
                    //a do while to check and make sure the users answer is a non-negative number
                    cout << "Hungry are we? It is " << (2 + (2 * (party.getRoomsExplored()/4))) << " gold per kg of ingredients, how many would you like?" << endl;
                    cin >> amount_purchased;
                }
                while (amount_purchased < 0);
                do
                {
                    //telling the cost of the purchased ingredients 
                    //another do while to check to make sure the users answer is a y or n
                    gold_spent = (amount_purchased * 2 + (2 * (party.getRoomsExplored()/4)));
                    cout << "You would like to spend " << gold_spent << " on ingredients? (y/n)" << endl;
                    cin >> user_ans_char;
                }
                while (user_ans_char != 'y' && user_ans_char != 'n');
                if (party.getGold() >= gold_spent && user_ans_char == 'y')
                {
                    //increasing the food the party has 
                    //decreasing the amount of gold the party has 
                    //also checking if the user has enough gold for the purchase and if they answered yes
                    party.setFood(amount_purchased + party.getFood());
                    party.setGold(party.getGold() - gold_spent);
                    cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                }
                else if (user_ans_char == 'n')
                {
                    //answering no 
                    cout << "Very well, the customer is always right." << endl;
                }
                else
                {
                    //answering yes but not having enough gold 
                    cout << "You are far too... light in pocket... for this purchase." << endl;
                }
                break;
            //cookware case 
            case 2:
                //printing the main cookware menu
                cout << "I have a several types of cookware, which one would you like?" << endl;
                cout << "Each type has a different probability of breaking when used, marked with (XX%)." << endl;
                cout << "Choose one of the following:" << endl;
                cout << "1. (25%) Ceramic Pot [" << (2 + (2 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "2. (10%) Frying Pan [" << (10 + (10 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "3. ( 2%) Cauldron [" << (20 + (20 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "4. Cancel" << endl;;
                cin >> user_ans;
                switch (user_ans)
                {
                    //ceramic pot
                    case 1:
                        do
                        {
                            //a do while loop to make sure the users answer is legal
                            cout << "How many would you like? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while (amount_purchased < 0);
                        do
                        {
                            //displaying how much gold they will be spending
                            //another do while to make sure that their answer is y or n
                            gold_spent = (amount_purchased * 2 + (2 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on cermaic cookware? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //answered yes and has enough gold for the purchase 
                            //a for loop to add as many cookware as the user purchased
                            for (int i = 0; i < amount_purchased; i++)
                            {
                                party.addCookware("P");
                            }
                            //decreasing gold
                            party.setGold(party.getGold() - gold_spent);
                            cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                        }
                        else if (user_ans_char == 'n')
                        {
                            //answering no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //answering yes, but not enough gold
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //frying pan
                    case 2:
                        do
                        {
                            //a do while to check to make sure the users answer is non negative 
                            cout << "How many would you like? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while (amount_purchased < 0);
                        do
                        {
                            //displaying the amount of gold they are about to spend 
                            //another do while to make sure the users answer is y or n
                            gold_spent = (amount_purchased * 10 + (10 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on frying pans? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //answered yes and has enough gold for the purchase 
                            //a for loop to add as many cookware as the user purchased 
                            for (int i = 0; i < amount_purchased; i++)
                            {
                                party.addCookware("F");
                            }
                            //decreasing the partys gold 
                            party.setGold(party.getGold() - gold_spent);
                            cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                        }
                        else if (user_ans_char == 'n')
                        {
                            //answered no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //answered yes, but does not have enough gold 
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //cauldron 
                    case 3:
                        do
                        {
                            //a do while loop to check if the users answer is a non-negative number
                            cout << "How many would you like? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while (amount_purchased < 0);
                        do
                        {
                            //a do while loop to make sure the users answer is y or n
                            //displaying how much gold they are about to spend 
                            gold_spent = (amount_purchased * 20 + (20 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on cauldrons? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answered yes and has enough gold for the purchase 
                            //a for loop to add as many cookware as the user purchased 
                            for (int i = 0; i < amount_purchased; i++)
                            {
                                party.addCookware("C");
                            }
                            //decreasing gold 
                            party.setGold(party.getGold() - gold_spent);
                            cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                        }
                        else if (user_ans_char == 'n')
                        {
                            //answered no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //answered yes, but not enough gold 
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //user want to exit menu
                    case 4:
                        cout << "Indeceisive are we?" << endl;
                        break;
                    //incorrect input 
                    default:
                        cout << "What? Enter a number off my menu you lobotomite!" << endl;
                        break;
                }
                break;
            //weapons case
            case 3:
                //displaying the main menu for weapons 
                //need a different user answer variable becasue if I used the original and the user answered 6 here 
                //it would exit the entire merchant menu
                cout << "I have a plentiful collection of weapons to choose from, what would you like?" << endl;
                cout << "Note that some of them provide you a special bonus in combat, marked by a (+X)." << endl;
                cout << "Choose one of the following:" << endl;
                cout << "1. Stone Club [" << (2 + (2 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "2. Iron Spear [" << (2 + (2 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "3. (+1) Mythril Rapier [" << (5 + (5 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "4. (+2) Flaming Battle-Axe [" << (15 + (15 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "5. (+3) Vorpal Longsword [" << (50 + (50 * (party.getRoomsExplored()/4))) << " gold]" << endl;
                cout << "6. Cancel" << endl;
                cin >> user_ans_sup;

                switch (user_ans_sup)
                {
                    //stone club
                    case 1:
                        do
                        {
                            //a do while to make sure the users answer is legal in two senses
                            //first, the answer must be non negative 
                            //and the total is not greater than 5 
                            cout << "How many would you like (only 5 weapons total)? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while ((amount_purchased < 0 || amount_purchased > 5) || amount_purchased + party.getWeaponsTotal() > 5);
                        do
                        {
                            //telling the user how much they are about to spend 
                            //a do while to check if the users answer in y or n
                            gold_spent = (amount_purchased * 2 + (2 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on stone clubs? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answered yes and has anough gold 
                            //double checking 
                            if (party.getWeaponsTotal() < 5)
                            {
                                //increasing the number of clubs
                                //increasin number of overall weapons
                                //decreasing gold
                                party.setNumClub(party.getNumClubs() + amount_purchased);
                                party.setWeaponsTotal(party.getWeaponsTotal() + amount_purchased);
                                party.setGold(party.getGold() - gold_spent);
                                cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                            }
                        }
                        else if (user_ans_char == 'n')
                        {
                            //user answers no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //user answers yes, but does not have enough gold
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //spears
                    case 2:
                        do
                        {
                            //a do while to check the users answer is legal 
                            //asking for the number of weapons
                            cout << "How many would you like (only 5 weapons total)? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while ((amount_purchased < 0 || amount_purchased > 5) || amount_purchased + party.getWeaponsTotal() > 5);
                        do
                        {
                            //a do while to make sure the users answer is y or n
                            //displaying the amount of money they are about to spend 
                            gold_spent = (amount_purchased * 2 + (2 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on iron spears? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answers yes and has enough gold 
                            //double checking 
                            if (party.getWeaponsTotal() < 5)
                            {
                                //increasing the number of spears 
                                //increasing the overall number of weapons
                                //decreasing gold 
                                party.setNumSpear(party.getNumSpears() + amount_purchased);
                                party.setWeaponsTotal(party.getWeaponsTotal() + amount_purchased);
                                party.setGold(party.getGold() - gold_spent);
                                cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                            }
                        }
                        else if (user_ans_char == 'n')
                        {
                            //user answers no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //user answers yes but does not have the gold 
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //rapiers
                    case 3:
                        do
                        {
                            //do while to check if the users answer is legal 
                            //asking for the amount to purchase 
                            cout << "How many would you like (only 5 weapons total)? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while ((amount_purchased < 0 || amount_purchased > 5) || amount_purchased + party.getWeaponsTotal() > 5);
                        do
                        {
                            //do while to make sure the users answer is y or n
                            //displaying the amount of gold that is about to be spent 
                            gold_spent = (amount_purchased * 5 + (5 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on (+1) mythril rapiers? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answers yes and has enough gold 
                            //double checking
                            if (party.getWeaponsTotal() < 5)
                            {
                                //increasing the number of rapiers 
                                //increasing the number of overall weapons
                                //decreasing the amount of gold 
                                party.setNumRapier(party.getNumRapiers() + amount_purchased);
                                party.setWeaponsTotal(party.getWeaponsTotal() + amount_purchased);
                                party.setGold(party.getGold() - gold_spent);
                                cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                            }
                        }
                        else if (user_ans_char == 'n')
                        {
                            //user answers no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //user does not have the gold
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //battleaxes
                    case 4:
                        do
                        {
                            //do while to check if the users answer is legal 
                            //asking for purchase amount 
                            cout << "How many would you like (only 5 weapons total)? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while ((amount_purchased < 0 || amount_purchased > 5) || amount_purchased + party.getWeaponsTotal() > 5);
                        do
                        {
                            //do while to check if the users answer is y or n
                            //displaying the amount of gold that is about to be spent 
                            gold_spent = (amount_purchased * 15 + (15 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on (+2) flaming battle-axes? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answers yes and has enough gold
                            if (party.getWeaponsTotal() < 5)
                            {
                                //increasing the number of battleaxes 
                                //increasing the weapons overall
                                //decreasing gold
                                party.setNumBattleaxe(party.getNumBattleaxes() + amount_purchased);
                                party.setWeaponsTotal(party.getWeaponsTotal() + amount_purchased);
                                party.setGold(party.getGold() - gold_spent);
                                cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                            }
                        }
                        else if (user_ans_char == 'n')
                        {
                            //user answers no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //user answers yes but lacks the gold
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //longswords
                    case 5:
                        do
                        {
                            //do while to check if the users answer is legal 
                            //asking for purchase amount 
                            cout << "How many would you like (only 5 weapons total)? (Enter a positive integer, or 0 to cancel)" << endl;
                            cin >> amount_purchased;
                        }
                        while ((amount_purchased < 0 || amount_purchased > 5) || amount_purchased + party.getWeaponsTotal() > 5);
                        do
                        {
                            //do while to check if the users answer is y or n
                            //displaying how much gold is about to be spent 
                            gold_spent = (amount_purchased * 50 + (50 * (party.getRoomsExplored()/4)));
                            cout << "You would like to spend " << gold_spent << " on (+3) vorpal longswords? (y/n)" << endl;
                            cin >> user_ans_char;
                        }
                        while (user_ans_char != 'y' && user_ans_char != 'n');
                        if (party.getGold() >= gold_spent && user_ans_char == 'y')
                        {
                            //user answers yes and has the gold 
                            //doublle checking 
                            if (party.getWeaponsTotal() < 5)
                            {
                                //increasing the number of longswords 
                                //increasing the number of weapons overall
                                //decreasing the amount of gold
                                party.setNumLongsword(party.getNumLongswords() + amount_purchased);
                                party.setWeaponsTotal(party.getWeaponsTotal() + amount_purchased);
                                party.setGold(party.getGold() - gold_spent);
                                cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                            }
                        }
                        else if (user_ans_char == 'n')
                        {
                            //user answers no
                            cout << "Very well, the customer is always right." << endl;
                        }
                        else
                        {
                            //user answers yes but lacks the gold 
                            cout << "You are far too... light in pocket... for this purchase." << endl;
                        }
                        break;
                    //user exits the menu
                    case 6:
                        cout << "Indeceisive are we?" << endl;
                        break;
                    //incorrect input
                    default:
                        cout << "What? Enter a number off my menu you lobotomite!" << endl;
                        break;
                }
                break;
            //armor
            case 4:
                do
                {
                    //do while to make sure users answer is non-negative
                    //asking for amount of armor 
                    cout << "In need of some protection? Armor is " << ( 5 + (5 * (party.getRoomsExplored()/4))) << " gold pieces per set, how many would you like?" << endl;
                    cin >> amount_purchased;
                }
                while (amount_purchased < 0);
                do
                {
                    //do while to make sure users answer is y or n
                    //displaying the amount of gold about to be spent 
                    gold_spent = (amount_purchased * 5 + (5 * (party.getRoomsExplored()/4)));
                    cout << "You would like to spend " << gold_spent << " on armor sets? (y/n)" << endl;
                    cin >> user_ans_char;
                }
                while (user_ans_char != 'y' && user_ans_char != 'n');
                if (party.getGold() >= gold_spent && user_ans_char == 'y')
                {
                    //user answers yes and has the gold 
                    //increasing armor 
                    //decreasing gold
                    party.setArmor(party.getArmor() + amount_purchased);
                    party.setGold(party.getGold() - gold_spent);
                    cout << "Fantastic, thank you for your kind patronage. What else may i get for you?" << endl;
                }
                else if (user_ans_char == 'n')
                {
                    //user answer no
                    cout << "Very well, the customer is always right." << endl;
                }
                else
                {
                    //user answers yes but does not have the gold
                    cout << "You are far too... light in pocket... for this purchase." << endl;
                }
                break;
            //treasures
            case 5:
                //printing the selling price of treasures 
                //then printing the amount of treasures the user has 
                cout << "Oooh, aquired some rarities or treasures have we? Let me see them and what fair market prices I can offer." << endl;
                cout << "Rubies: 150 | Necklaces: 100 | Bracelets: 50 | Celestine: 25 | Garnet: 5" << endl;
                party.printTreasureNumber();
                cout << endl;
                //calculating the total selling value of the treasures the user has
                total_sale = (party.getNumRubies() * 150) + (party.getNumNecklaces() * 100) + (party.getNumBracelets() * 50) + (party.getNumCelestine() * 25) + (party.getNumGarnet() * 5);
                do
                {
                    //a do while to make sure the users answer is y or n
                    //asking if the user is okay with selling all their treasures for x amount of gold
                    cout << "Sell the merchant all your treasures for " << total_sale << " gold pieces? (y/n)" << endl;
                    cin >> user_ans_char;
                }
                while (user_ans_char != 'y' && user_ans_char != 'n');
                if (user_ans == 'y')
                {
                    //user answered yes
                    //increasing gold
                    //setting every treasure in the users inventory to 0
                    party.setGold(party.getGold() + total_sale);
                    party.setNumRubies(0);
                    party.setNumNecklaces(0);
                    party.setNumBracelets(0);
                    party.setNumCelestine(0);
                    party.setNumGarnet(0);
                }
                else if (user_ans == 'n')
                {
                    //user answered no
                    cout << "Very well, not like another merchant wandering is around who is able to buy those." << endl;
                }
                break;
            //user exits menu
            case 6:
                cout << "Well then good luck to you adventurer, you will surely need it." << endl;
                break;
            //incorrect input
            default:
                cout << "What? Enter a number off my menu you lobotomite!" << endl;
                break;
        }
    }
    while (user_ans != 6);

    //returning party
    //becasue classes are not pass by reference, so I pass in a copy of the original party
    //then return this copy party and set it equal to the original
    //so any changes made in this function carry over to the original party
    return party;
}