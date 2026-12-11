#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include "Monster.h"
#include "Party.h"
#include "PartyMember.h"
#include "Player.h"
using namespace std;

int main()
{
    PartyMember member1 = PartyMember();
    assert(member1.getName() == "Defaultey The Great");
    assert(member1.getHunger() == 100);
    assert(member1.getHealth() == 100);
    assert(member1.getStatus() == true);

    PartyMember member2 = PartyMember("Robert");
    assert(member2.getName() == "Robert");
    assert(member2.getHunger() == 100);
    assert(member2.getHealth() == 100);
    assert(member2.getStatus() == true);

    Player player1 = Player();
    assert(player1.getName() == "Defaultey The Great");
    assert(player1.getHunger() ==100);
    assert(player1.getHealth() == 100);
    assert(player1.getStatus() == true);

    Player player2 = Player("Billy");
    assert(player2.getName() == "Billy");
    assert(player2.getHunger() == 100);
    assert(player2.getHealth() == 100);
    assert(player2.getStatus() == true);

    Party party1 = Party();
    assert(party1.getPartyStored() == 4);
    assert(party1.getPartyMemberAt(0).getName() == "Defaultey The Great");
    assert(party1.getPartyMemberAt(1).getName() == "Defaultey The Great");
    assert(party1.getPartyMemberAt(2).getHealth() == 100);
    assert(party1.getPartyMemberAt(3).getHunger() == 100);
    assert(party1.getGold() == 100);
    assert(party1.getKeys() == 0);
    assert(party1.getFood() == 5);
    assert(party1.getRoomsExplored() == 0);
    assert(party1.getWizardAnger() == 0);
    assert(party1.getMonstersStored() == 21);
    assert(party1.getMonsterSize() == 21);
    assert(party1.getPartyMemberAt(1).getWeaponDamage() == 0);
    party1.setPartyMemberWeapon(2, 5, 'M');
    assert(party1.getPartyMemberAt(2).getWeaponDamage() == 5);
    assert(party1.getPartyMemberAt(2).getWeaponName() == 'M');
    party1.setPartyMemberHealth(2, 6);
    party1.setPartyMemberHunger(2, 500);
    assert(party1.getPartyMemberAt(2).getHealth() == 6);
    assert(party1.getPartyMemberAt(2).getHunger() == 500);
    party1.setPartyMemberHealth(6, 6);
    party1.setPartyMemberHunger(6, 500);
    assert(party1.getPartyMemberAt(2).getHealth() == 6);
    assert(party1.getPartyMemberAt(2).getHunger() == 500);

    Party party2 = Party("Dindur", "Blindur", "Frindur", "Limbur", "Monster.txt");
    assert(party2.getMonsterAt(0).getName() == "Animated Armor");
    assert(party2.getMonsterAt(0).getLevel() == 1);
    assert(party2.getMonsterAt(0).getAttack() == 2);
    assert(party2.getMonsterAt(0).getHealth() == 5);
    assert(party2.getMonsterAt(20).getName() == "Sorcerer");
    assert(party2.getMonsterAt(20).getLevel() == 6);
    assert(party2.getMonsterAt(20).getAttack() == 12);
    assert(party2.getMonsterAt(20).getHealth() == 30);
    party2.removePartyMemberAt(2);
    assert(party2.getPartyMemberAt(2).getName() == "Limbur");

    return 0;
}