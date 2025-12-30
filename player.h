#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class player {
    private:
        string name; // player's name
        int score; // player's score
        vector<char> letters; // letters on the player's rack
    public:
        player(string name) : name(name), score(0), letters(0) {} // constructor to initialize player with name and score
        player& operator=(const player &other); // assignment operator
        void setName(const string& newName); // set the player's name
        string getName() const; // get the player's name
        void setScore(int newScore); // set the player's score
        int getScore() const; // get the player's score
        void setLetters(char newLetter); // set letters on the player's rack
        void addscore(int points); // add points to the player's score
        void displayLetters() const; // display letters on the player's rack
        int lettersLength() const; // get number of letters on the player's rack
        void displayScore() const; // display score of the current player
        const vector<char>& getLetters() const; // get letters on the player's rack
        void removeLetter(char letter); // remove letter from the player's rack
};