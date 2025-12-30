#include "game.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <algorithm>
#include <map>
#include <sstream>
using namespace std;

void game::startGame() {
game_interface.organizeLogo(); 
askForData();
playGame();
}

void game::nextTurn() {
    player_turn = (player_turn + 1) % player_number;
    cout << "It's player " << player_turn + 1 << "'s turn." << endl;
}

void game::askForData() {
    bool validInput = false;
    
    while (!validInput) {
        cout << "Please enter number of players: ";
        
        // Check if input is a number
        if (!(cin >> player_number)) {
            clearScreen();
            cout << "Invalid input. Please enter a number between 2 and 4." << endl;
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            continue;
        }
        
        // Check if number is in valid range
        if (player_number < 2 || player_number > 4) {
            clearScreen();
            cout << "Invalid number of players. Please enter a number between 2 and 4." << endl;
           
        } else {
            validInput = true;
        }

        dictionary_file = "dictionary.txt";
        string user_input;
        cout<<"Select dictionary file (default dictionary.txt): ";
        getline(std::cin, user_input);

        if (!user_input.empty()) {
            dictionary_file = user_input;
        }
    }
    
    /*cout << "Number of players set to: " << player_number << endl;
    UpdatePlayerNumber(player_number);*/
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer

    for(int i = 0; i < player_number; ++i) {
        string name;
        cout << "Please enter name of player " << i + 1 << ": ";
        getline(cin, name); // Use getline to allow spaces in names
        player newPlayer(name); //initialize player with name
        players.push_back(newPlayer);
    }

    displayPlayers();
    players[1].displayLetters(); //display letters of player 1
}

void game::UpdatePlayerNumber(int new_player_number) {
    player_number = new_player_number;
}

void game::displayPlayers() {
    cout << "Players in the game:" << endl;
    for (int i = 0; i < player_number; ++i) {
        cout << players[i].getName() << endl;
    }
}

void game::playGame() {
    game_board.print(); // Print the game board
    bag = initializeBag(); // Initialize the bag of letters 
        // For now, just simulate a turn by waiting for user input
    while (bag.size() > 0) {
        //cout<<"players[player_turn].lettersLength(): "<<players[player_turn].lettersLength()<<endl;
        drawLetters(bag, players[player_turn]);
        clearScreen(); // Clear the screen for the next turn
        //----------
        game_board.print(); // Print the game board
        game_interface.addEndlines(2);
        players[player_turn].displayScore(); // Display score of the current player
        game_interface.addEndlines(2);
        players[player_turn].displayLetters(); // Display letters of the current player
//-----COMMANDS-------
        enterCommand();
//------------
        clearScreen();
        nextTurn();
    }
    cout << "Game over! No more letters in the bag." << endl;
    cout << "Final scores:" << endl;
    for (const auto& player : players) {
        cout << player.getName() << ": " << player.getScore() << endl;
    }
    cout << "Thank you for playing!" << endl;
}

vector<char> game::initializeBag() {
    // letter distribution according to Scrabble rules
    const std::vector<std::pair<char, int>> letterDistribution = {
        {'A', 9}, {'B', 2}, {'C', 2}, {'D', 4}, {'E', 12}, 
        {'F', 2}, {'G', 3}, {'H', 2}, {'I', 9}, {'J', 1}, 
        {'K', 1}, {'L', 4}, {'M', 2}, {'N', 6}, {'O', 8}, 
        {'P', 2}, {'Q', 1}, {'R', 6}, {'S', 4}, {'T', 6}, 
        {'U', 4}, {'V', 2}, {'W', 2}, {'X', 1}, {'Y', 2}, 
        {'Z', 1}, {' ', 2}  // blank/blank tile
    };

    vector<char> bag;
    
    // give letters to the bag according to their distribution
    for (const auto& [letter, count] : letterDistribution) {
        for (int i = 0; i < count; ++i) {
            bag.push_back(letter);
        }
    }

    // mix the letters in the bag
    random_device rd;
    mt19937 g(rd());
    shuffle(bag.begin(), bag.end(), g);

    return bag;
}

bool game::checkWordInDictionary(const string& word) {
    // if space not found find normally
    if (word.find(' ') == string::npos) {
        dictionary dict(word, dictionary_file);
        return dict.exists(dict.getFilename(), word);
    }

    vector<size_t> spacePositions;
    for (size_t i = 0; i < word.size(); ++i) {
        if (word[i] == ' ') {
            spacePositions.push_back(i);
        }
    }

    if (spacePositions.size() > 2) {
        cout << "E: Word has more than 2 spaces." << endl;
        return false;
    }

    // Generate every combination
    vector<string> possibleWords;
    string tempWord = word;

    // If 1 space
    if (spacePositions.size() == 1) {
        for (char c = 'A'; c <= 'Z'; ++c) {
            tempWord[spacePositions[0]] = c;
            possibleWords.push_back(tempWord);
        }
    } 
    // If 2 spaces
    else if (spacePositions.size() == 2) {
        for (char c1 = 'A'; c1 <= 'Z'; ++c1) {
            for (char c2 = 'A'; c2 <= 'Z'; ++c2) {
                tempWord[spacePositions[0]] = c1;
                tempWord[spacePositions[1]] = c2;
                possibleWords.push_back(tempWord);
            }
        }
    }

    // Check every combination in the dictionary
    dictionary dict("", dictionary_file);
    for (const string& candidate : possibleWords) {
        if (dict.exists(dict.getFilename(), candidate)) {
            cout << "Word found: " << candidate << endl;
            return true;
        }
    }
    return false;
}

bool game::canFormWord(const vector<char>& playerLetters, const string& word) {
    vector<char> tempLetters = playerLetters;
    for (char c : word) {
        auto it = find(tempLetters.begin(), tempLetters.end(), toupper(c));
        if (it == tempLetters.end()) {
            return false;
        }
        tempLetters.erase(it);
    }
    return true;
}

void game::enterCommand() {
    string command;
    cout<<">>> ";
    getline(cin,command); // Use getline to allow spaces in commands
    transform(command.begin(), command.end(), command.begin(), ::toupper);
    if (command.rfind("PW", 0) == 0 || command.rfind("PLACEWORD", 0) == 0) {
        if(processPlaceWordCommand(command)==0) {
            cout<<"Word placed successfully!"<<endl;
        }
        enterCommand();
        //this_thread::sleep_for(chrono::milliseconds(2500)); // Sleep for 2 seconds
    } else if(command.rfind("CHECKMULTIPLAYER", 0) == 0 || command.rfind("CM", 0) == 0) {
        istringstream iss(command);
        string command;
        int x, y;
        iss >> command;
        iss >> x >> y; // Read x and y coordinates

        game_board.checkMultipliers(x, y); // Example of checking multipliers
        enterCommand(); // Ask for command again if invalid
        return;
    } else if (command.rfind("XX", 0) == 0)
    {
        cout<<"xx"<<endl;
        this_thread::sleep_for(chrono::seconds(2)); // Sleep for 2 seconds
        enterCommand();

    } else if(command.rfind("CHANGELETTER", 0) == 0 || command.rfind("CL ", 0) == 0)
    { 
    string characters = extractQuotedText(command); // Extract the quoted text
    //cout<<"Characters to be changed: "<<characters<<endl; //debug
    transform(characters.begin(), characters.end(), characters.begin(), ::toupper);
    if(changeLetters(characters)==true){
        cout<<"Letters changed successfully!"<<endl;
    }
    enterCommand();
    }else if(command.rfind("EXIT", 0) == 0) {
        cout<<"Exiting game..."<<endl;
        return; // Exit the game
    }else if(command.rfind("HELP", 0) == 0 || command.rfind("H", 0) == 0) {
        game_interface.displayHelp(); // Display help information
        enterCommand(); // Ask for command again after displaying help
        
    }else if(command.rfind("CHECKINDICTIONARY", 0) == 0 || command.rfind("CID", 0) == 0) {
        string word = extractQuotedText(command); // Extract the quoted text
        //cout<<"Word to be checked: "<<word<<endl; //debug
        if(checkWordInDictionary(word)==true) {
            cout<<"Word found in the dictionary!"<<endl;
        }else {
            reverse(word.begin(), word.end());
            if(checkWordInDictionary(word)==true) {
                cout<<"Word found in the dictionary!"<<endl;
            }
            else {
                reverse(word.begin(), word.end());
                cout << "W: No combination of " << word << " exists in the dictionary." << endl;
            }
        }
        enterCommand(); // Ask for command again after checking the dictionary
    }else if(command.rfind("SHOWBAG", 0) == 0 || command.rfind("SB", 0) == 0) {
        cout<<"in total: "<<bag.size()<<endl;
        if(bag.size() == 0){
            cout<<"Bag is empty"<<endl;
        }
        else{
        cout<<"Letters in the bag: ";
        for(char letter : bag) {
            cout<<letter<<" ";
        }
        cout<<endl;
        }
        enterCommand(); // Ask for command again after showing the bag
    
    }else if(command.rfind("DISPLAYLETTERS", 0) == 0 || command.rfind("DL", 0) == 0) {
        if(players[player_turn].lettersLength() == 0) {
            cout<<"E: Current player has no letters."<<endl;
        } else {
            players[player_turn].displayLetters(); // Display letters of the current player
        }
        enterCommand(); // Ask for command again after displaying letters
    }else if(command.rfind("CLEAR", 0) == 0) {
        //drawLetters(bag, players[player_turn]); // Draw letters for the current player
        clearScreen(); // Clear the screen
        game_board.print(); // Print the game board again
        players[player_turn].displayScore(); // Display score of the current player
        game_interface.addEndlines(2);
        players[player_turn].displayLetters(); // Display letters of the current player
        enterCommand(); // Ask for command again after clearing the screen
    } else if(command.rfind("DD ", 0) == 0){
        istringstream iss(command);
        int x;
        iss>>command>>x;
        cout<<"x: "<<x<<endl;
        for(int i=0; i<x; i++){
            bag.pop_back();
        }
    }else {
        cout<<"Invalid command. Try again."<<endl;
        enterCommand(); // Ask for command again if invalid
        return;
    }
    //this_thread::sleep_for(chrono::seconds(4));
}

string game::extractQuotedText(const string& input) {
    size_t start = input.find('"');
    size_t end = input.find('"', start + 1);
    if (start != string::npos && end != string::npos) {
        return input.substr(start + 1, end - start - 1);
    }
    return "";
}

int game::processPlaceWordCommand(const string& fullCommand) {
    istringstream iss(fullCommand);
    string command, word;
    int x, y;
    char direction;
    
    iss >> command;
    
    string rest;
    getline(iss, rest);
    //cout<<"rest: "<<rest<<endl;
    //cout<<"command: "<<command<<endl;        
        size_t quote_pos = rest.find('"');
        if (quote_pos != string::npos) {
            word = extractQuotedText(rest);
            rest = rest.substr(rest.find('"', quote_pos + 1) + 1);
        } else {
            istringstream rest_stream(rest);
            rest_stream >> word;
            rest = rest.substr(word.length());
        }
        
        istringstream coord_stream(rest);
        if (!(coord_stream >> x >> y >> direction)) {
            cout << "E: Invalid coordinates/direction format!" << endl;
            return 1;
        }
        
        transform(word.begin(), word.end(), word.begin(), ::toupper);
        direction = toupper(direction);

        x -= 1;
        y -= 1;
        
        if (word.empty()) {
            cout << "E: Word cannot be empty!" << endl;
            return 1;
        }
        
        if (x < 0 || x > 14 || y < 0 || y > 14) {
            cout << "E: Invalid coordinates. Please enter values between 1 and 15." << endl;
            return 1;
        }
        
        if (direction != 'H' && direction != 'V') {
            cout << "E: Invalid direction. Please enter 'h' for horizontal or 'v' for vertical." << endl;
            return 1;
        }

        if (direction == 'H') {
            if (y + word.length() > 15) {
                cout << "E: Word does not fit on the board horizontally!" << endl;
                return 1;
            }
        } else {
            if (x + word.length() > 15) {
                cout << "E: Word does not fit on the board vertically!" << endl;
                return 1;
            }
        }

        //- - - - - ! ! ! ! ! - - - - -

        //Check if word can be place or if it will overlap with other letters
        if(direction == 'V') {
            for(int i = x; i < x + static_cast<int>(word.length()); ++i) {
                //cout<<"THIS LINE: y: "<<y<<", i: "<<i<<" "<<game_board.getTile(i, y).getValue()<<" "<<game_board.getTile(i, y).getLetter()<<" "<<game_board.getTile(i, y).getMultiplier()<<" empty: "<<game_board.isEmpty(i,y)<<endl;
                if(!game_board.isEmpty(i, y) && game_board.getTile(i, y).getLetter() != word[i-x]) {
                    cout<<"E: Words not matchng vertically!"<<endl;
                    return 1;
                }
            }
            for(int i = x; i < x + static_cast<int>(word.length()); ++i) {
                if (!game_board.isEmpty(i, y) && game_board.getTile(i, y).getLetter() == word[i-x]) {
                    players[player_turn].setLetters(word[i-x]);
                }
            }
        }

        if(direction == 'H') {
            for(int i = y; i < y + static_cast<int>(word.length()); ++i) {
                if(!game_board.isEmpty(x, i) && game_board.getTile(x, i).getLetter() != word[i-y]) {
                    cout << "E: Words not matching horizontally!" << endl;
                    return 1;
                }
            }
            for(int i = y; i < y + static_cast<int>(word.length()); ++i) {
                if (!game_board.isEmpty(x, i) && game_board.getTile(x, i).getLetter() == word[i-y]) {
                    players[player_turn].setLetters(word[i-y]);
                }
            }
        }

        if (!canFormWord(players[player_turn].getLetters(), word)) {
            cout << "E: The player doesn't have the necessary letters!" << endl;
            return 1;
        }

        if(checkWordInDictionary(word) == false){ // Check if the word exists in the dictionary
        cout<<"W: Word not found in the dictionary!"<<endl;
        }

        //PLACING WORD ON BOARD

        int multi_player = 1; //will be used to calculate score
        int score = 0; //will be used to calculate score

        for(int i = 0; i < static_cast<int>(word.length()); ++i) {
            if (direction == 'V') {
                game_board.placeLetter(word[i], x + i, y);
                score += getLetterValue(word[i]);
                //cout<<"Letter: "<<word[i]<<" x: "<<x+i<<" y: "<<y<<"value: "<<getLetterValue(word[i])<<endl;
                game_board.getTile(x + i, y).setValue(getLetterValue(word[i]));
                players[player_turn].removeLetter(word[i]);
                //cout<<"Leter multiplayer: "<<game_board.getTile(x + i, y).getLetterMultiplier()<<endl;
                score += getLetterValue(word[i]) * game_board.getTile(x + i, y).getLetterMultiplier() - 1;
                //cout<<"score: "<<score<<endl;
                //cout<<"Word multiplier: "<<game_board.getTile(x + i, y).getWordMultiplier()<<endl;
                multi_player *= game_board.getTile(x + i, y).getWordMultiplier(); //multiply score by word multiplier
            } else {
                game_board.placeLetter(word[i], x, y + i);
                score += getLetterValue(word[i]);
                //cout<<"Letter: "<<word[i]<<" x: "<<x+i<<" y: "<<y<<"value: "<<getLetterValue(word[i])<<endl;
                game_board.getTile(x, y + i).setValue(getLetterValue(word[i]));
                players[player_turn].removeLetter(word[i]);
                //cout<<"Leter multiplayer: "<<game_board.getTile(x, y + i).getLetterMultiplier()<<endl;
                score += getLetterValue(word[i]) * game_board.getTile(x, y + i).getLetterMultiplier() - 1;
                //cout<<"score: "<<score<<endl;
                //cout<<"Word multiplier: "<<game_board.getTile(x, y + i).getWordMultiplier()<<endl;
                multi_player *= game_board.getTile(x, y + i).getWordMultiplier(); //multiply score by word multiplier
            }
        }
        //cout<<"Score: "<<score<<endl;
        //cout<<"Multiplier: "<<multi_player<<endl;
        //cout<<"Score: "<<score*multi_player<<endl; 
        players[player_turn].addscore(multi_player*score); // Add score to the player
        //cout << "Placing word: \"" << word << "\" at (" << x << "," << y << ") direction: " << direction << endl;
        return 0;
}


bool game::changeLetters(const string characters) {
    vector<char> letters, copy;
    bool found = false;
    auto& players_letters = players[player_turn].getLetters();

    for(int i=0; i<players[player_turn].lettersLength(); ++i) {
        copy.push_back(players_letters[i]);
    } //copying player's letters to another vector

    for(int i=0; i<static_cast<int>(characters.length()); ++i) {
        found = false;
        for(int j=0; j<static_cast<int>(copy.size()); ++j) {
            if(copy[j] == characters[i] && found == false) {
                copy.erase(copy.begin() + j);
                found = true;
                break;
            }
        }
        if(!found) {
            letters.push_back(characters[i]);
        }
    } //checking if player has the letter

    if(letters.size() > 0) {
        cout << "E: You don't have the letter ";
        for(int i=0; i<static_cast<int>(letters.size()); ++i) {
            cout<< letters[i] << " ";
        }
        cout << endl;
        return false;
    } //if player doesn't have the letter, return error

    for(int i=0; i<static_cast<int>(characters.length()); ++i) {
        auto it = std::find(players[player_turn].getLetters().begin(), players[player_turn].getLetters().end(), characters[i]);
        if (it != players[player_turn].getLetters().end()) {
            bag.push_back(characters[i]);
            players[player_turn].removeLetter(characters[i]);
        }
    } //removing letters from player's letters

    random_device rd;
    mt19937 g(rd());
    shuffle(bag.begin(), bag.end(), g); // Shuffle the bag again

    return true; //return success
}


int game::getLetterValue(char letter) {
    letter = toupper(letter);
    
    switch(letter) {
        case ' ':
            return 0;
        
        case 'G': case 'D': 
            return 2;

        case 'B': case 'C': case 'M': case 'P':
            return 3;

        case 'F': case 'H': case 'V': case 'W': 
        case 'Y':
            return 4;
        
        case 'K':
            return 5;

        case 'J': case 'X':
            return 8;
        
        case 'Q': case 'Z':
            return 10;
        
        default:
            return 1;
    }
}

void game::addPlayer(const std::string& name) {
    player newPlayer(name);
    players.push_back(newPlayer);
}

void game::drawLetters(vector<char>& bag, player& p) {
    while (p.lettersLength() < 7) {
        if(bag.empty()){
            cout<<"W: No more letters!"<<endl;
            exit(0);
        }
        char letter = bag.back();  // Get the last letter from the bag
        bag.pop_back();  // Remove the letter from the bag
        cout << "Letter drawn: " << letter << endl;
        p.setLetters(letter);  // Add the letter to the player's letters
        cout << p.getName() << "'s turn" << endl;
        p.displayLetters();  // Display letters of the current player
        cout << "Letter's length: " << p.lettersLength() << endl;  // Display letters of the current player
    }
}

std::vector<player>& game::getPlayers() { 
    return players; 
}