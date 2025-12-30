#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <iostream>
#include <stdexcept> // for std::out_of_range
#include "tile.h"

using namespace std;

class board {
    private:
        vector<std::vector<tile>> grid;
    public:
        static const int SIZE = 15;
        board();
        void placeLetter(char letter, int row, int col); // Place a letter on the board at given position
        bool isEmpty(int row, int col) const; // Check if the tile is empty
        void print() const; // Print the board with colors and formatting
        void checkMultipliers(int row, int col) const; // Check multipliers at given position
        void initializeMultipliers(); // Initialize multipliers on the board
        tile& getTile(int row, int col); // Get tile reference for direct access
};

#endif