#pragma once

#include "board.h"
#include "dictionary.h"
#include "player.h"
#include "interface.h"
#include <iostream>

using namespace std;

class game {
    private:
        int player_number; // Number of players
        int player_turn; // Current player's turn
        vector<char> bag; // Vector to store letters in the bag
        vector<player> players; // Vector to store players and informations about them
        board game_board; // Board object to represent the game board
        string dictionary_file; // File name for the dictionary
        interface game_interface; // Interface object for displaying the game logo and other information

    public:
        game() : player_number(0), player_turn(0) {} // Constructor to initialize player number and turn`
        void UpdatePlayerNumber(int new_player_number); // Function to update the number of players
        void startGame(); // Function to start the game grom the beginning
        void nextTurn(); // Function to switch to the next player
        void askForData(); // Function to ask for player data 
        void displayPlayers(); //debug function to display players
        void playGame(); // Function to start reading commands
        vector<char> initializeBag(); // Function to initialize the bag of letters
        bool checkWordInDictionary(const string& word); // Function to check if the word exists in the dictionary, returns true if it does
        bool canFormWord(const std::vector<char>& playerLetters, const std::string& word); // Function to check if the player can form the word with their letters
        void enterCommand(); // Function to enter commands and execute them
        string extractQuotedText(const string& input); // Function to extract quoted text from the command
        int processPlaceWordCommand(const string& fullCommand); // Function to process the place word command
        int getLetterValue(char letter); // Function to get the value of a letter (used in scoring)
        void addPlayer(const std::string& name); // Function to add a player to the game
        void drawLetters(vector<char>& bag, player& p); // Function to draw letters from the bag for the current player
        bool changeLetters(const string characters); // Function to change letters in the player's rack
        std::vector<player>& getPlayers(); // Function to draw letters from the bag for the current player
};