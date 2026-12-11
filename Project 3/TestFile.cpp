#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include <vector>
#include <cctype>
using namespace std;

bool rockPaperScissors();
bool merchantRiddles();
int searchCookwareFor(string cookware, vector<string> cookware_);
vector<string> removeCookwareAt(int position, vector<string> cookware_);
bool writeScore(string success);

int main()
{
    bool victory;
    string user_ans_string;
    int user_ans = 0, food = 100;

    victory = writeScore("Victory!");

    cout << victory << endl;

    /*
    do
    {
        cout << "How much would you like to cook?" << endl;
        cin >> user_ans;
    }
    while (user_ans < 0 || user_ans > food);
    */

    /*

    for (int i = 0; i < user_ans_string.length(); i++)
    {
        user_ans_string[i] = toupper(user_ans_string[i]);
    }

    cout << user_ans_string << endl;

    */

    /*
    vector<string> cookware;

    
    
    cookware.push_back("P");
    cookware.push_back("F");
    cookware.push_back("C");
    cookware.push_back("P");

    /*

    cookware = removeCookwareAt(searchCookwareFor("P", cookware), cookware);

    cout << cookware.at(0) << endl;
    cout << cookware.at(1) << endl;
    cout << cookware.at(2) << endl;
    cout << cookware.at(3) << endl;

    */


    /*
    do
    {
        cout << "You havce decided to sit down and cook a meal, choose your cookware." << endl;
        cout << "Chance of breaking: Cermic Pot 25% | Frying Pan 10% | Cauldron 2%" << endl;
        getline(cin, user_ans_string);

        user_ans_string[0] = toupper(user_ans_string[0]);
    }
    while (user_ans_string != "P" && user_ans_string != "F" && user_ans_string != "C" || searchCookwareFor(user_ans_string, cookware) == -1);
    
    cout << user_ans_string << endl;
    */
    

    //srand(time(0));

    //cout << rand() % 1;

    //victory = rockPaperScissors();
    //victory = merchantRiddles();

    /*
    if (victory)
    {
        cout << "Yay";
    }
    else if (!victory)
    {
        cout << "Boo";
    }
    */
}

bool writeScore(string success)
{
    ofstream fon;

    fon.open("Test.txt", ios::app);

    if (fon.is_open())
    {
        fon << endl << success << endl;
        return true;
    }
    else
    {
        return false;
    }
}

vector<string> removeCookwareAt(int position, vector<string> cookware_)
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

    return cookware_;
}

int searchCookwareFor(string cookware, vector<string> cookware_)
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

bool merchantRiddles()
{
    int rand_num = 0;
    string user_ans;

    rand_num = rand() % 5 + 1;

    switch (rand_num)
    {
        case 1:
            cout << "What has 4 legs in the morning, 2 legs during the day, and 3 legs in the evening?" << endl;
            getline(cin, user_ans);

            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            if (user_ans == "man" || user_ans == "human" || user_ans == "humans")
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
        case 2:
            cout << "What gets bigger the more you take out of it?" << endl;
            getline(cin, user_ans);

            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            if (user_ans == "a hole" || user_ans == "hole" || user_ans == "holes")
            {
                return true;
            }
            else 
            {
                return false;
            }
            break;
        case 3:
            cout << "What is brown and sticky?" << endl;
            getline(cin, user_ans);

            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            if (user_ans == "a stick" || user_ans == "stick" || user_ans == "sticks")
            {
                return true;
            }
            else 
            {
                return false;
            }
            break;
        case 4:
            cout << " What has lots of eyes, but cannot see?" << endl;
            getline(cin, user_ans);

            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            if (user_ans == "a potato" || user_ans == "potato" || user_ans == "potatoes")
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
        case 5:
            cout << "I do not know, what is the capital of Mexico? Google it even I do not care." << endl;
            getline(cin, user_ans);

            for (int i = 0; i < user_ans.length(); i++)
            {
                user_ans[i] = tolower(user_ans[i]);
            }

            if (user_ans == "mexico city")
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
    }

    return true;
}

bool rockPaperScissors()
{
    int rand_num = 0, losses = 0, user_ans = 0;

    cout << "You did not have a key so now you have been treapped in a door puzzle!" << endl;
    cout << "You must now play Boulder Parchment Shears with the door to pass!" << endl;
    cout << "Boulder beats Shears, Parchment beats Boulder, Shears beat Parchment." << endl;
    cout << "If you lose to the door 3 times, a party member will be randomly killed, be warned!" << endl;

    do
    {
        do
        {
            cout << "Pick a thing to use" << endl;
            cout << "1. Boulder" << endl << "2. Parchment" << endl << "3. Shears" << endl;
            cin >> user_ans;
        }
        while (user_ans < 1 || user_ans > 3);

        rand_num = rand() % 3 + 1;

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

        if ((user_ans == 1 && rand_num == 3) || (user_ans == 2 && rand_num == 1) || (user_ans == 3 && rand_num == 2))
        {
            return true;
        }
        else if ((user_ans == 1 && rand_num == 2) || (user_ans == 2 && rand_num == 3) || (user_ans == 3 && rand_num == 1))
        {
            losses++;
            cout << "That is " << losses << " losses... " << 3 - losses << " more until total defeat." << endl;
        }
        else if (user_ans == rand_num)
        {
            cout << "Tie, nothing happens." << endl;
        }
    }
    while (losses < 3);

    return false;
}