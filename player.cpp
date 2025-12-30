#include "player.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

void player::setName(const string& newName) {
    name = newName;
}

string player::getName() const {
    return name;
}

void player::setScore(int newScore) {
    score = newScore;
}

int player::getScore() const {
    return score;
}

void player::setLetters(char newLetter) {
    letters.push_back(newLetter);
}

void player::addscore(int points) {
    score += points;
}

void player::displayLetters() const {
    if (letters.empty()) {
        std::cout << "Curent player has no letters.\n";
        return;
    }

    // violet color for the box
    const string BOX_COLOR = "\033[95m";
    const string RESET = "\033[0m";

    //calculate the width of the box based on the number of letters
    const int TILE_WIDTH = 4; // " A |"
    const int LINE_WIDTH = 7 * TILE_WIDTH + 1; // 29 characters for 7 letters

    string line(LINE_WIDTH, '-');
    cout << BOX_COLOR << line << RESET << "\n";
    
    cout << BOX_COLOR << "|" << RESET;
    for (char letter : letters) {
        cout << " " << letter << " " << BOX_COLOR << "|" << RESET;
    }
    
    for (int i = letters.size(); i < 7; ++i) {
        cout << "   " << BOX_COLOR << "|" << RESET;
    }
    cout << "\n" << BOX_COLOR << line << RESET << "\n";
}

int player::lettersLength() const {
    return letters.size();
}

void player::displayScore() const {
    const string RESET = "\033[0m";
    const string RED_BG = "\033[41;1m";
    const string BOLD = "\033[1m";
    
    cout << BOLD << "\n  Player: " << name << "  " << RESET;
    cout << RED_BG << "[" << setw(4) << score << "]" << RESET << "\n";
}

const vector<char>& player::getLetters() const {
    return letters;
} 

void player::removeLetter(char letter) {
    auto it = find(letters.begin(), letters.end(), letter);
    if (it != letters.end()) {
        letters.erase(it);
    }
    else {
        throw out_of_range("Letter not found in player's rack.");
    }
}

player& player::operator=(const player &other) {
    if (this != &other) { 
            name = other.name;
            score = other.score;
            letters = other.letters;
        }
        return *this;
    }