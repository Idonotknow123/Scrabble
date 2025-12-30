#pragma once

#include <iostream>
#include <vector>
#include <stdexcept> // for std::out_of_range
#include <string>

using namespace std;

class tile{
    private:
        char letter; // The letter placed on this tile (e.g., 'A', 'B', etc.)
        int multiplier; // Multiplier value for this tile (e.g., 2 for double letter/word)
        bool multiplierType; // true - word, false - letter
        int value; // value is used to calculate if given word can be placed on the board
    public:
        tile() : letter('\0'), multiplier(1) {} // default constructor
        void setLetter(char c) { letter = c; } // set letter on tile
        char getLetter() const { return letter; } // get letter on tile
        void setMultiplier(int value, bool type); // set multiplier on tile (type: true for word, false for letter)
        int getMultiplier() const; // get multiplier on tile
        int getWordMultiplier() const; // return word multiplier if type is word
        int getLetterMultiplier() const; // return letter multiplier if type is letter
        int setValue(int value) { this->value = value; return value; } // set value of tile
        int getValue() const { return value; } // get value of tile
    };