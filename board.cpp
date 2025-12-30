#include "tile.h"
#include "board.h"
#include <iomanip>

using namespace std;

board::board() {
    grid.resize(SIZE, std::vector<tile>(SIZE));
    initializeMultipliers();
}

void board::placeLetter(char letter, int row, int col) {
    if(row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw out_of_range("Invalid tile position");
    }
    letter = toupper(letter); // make letter uppercase
    if((letter < 'A' || letter > 'Z') && letter != ' ') {
        throw invalid_argument("Invalid letter");
    }
    grid[row][col].setLetter(letter);
}

bool board::isEmpty(int row, int col) const {
    if(row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw out_of_range("Invalid tile position");
    }
    return grid[row][col].getLetter() == '\0';
}

void board::print() const {
    const int CELL_WIDTH = 5;
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[41m";
    const std::string BLUE = "\033[44m";
    const std::string CYAN = "\033[46m";
    const std::string PINK = "\033[45m";
    const std::string GREEN = "\033[42m";
    const std::string YELLOW = "\033[43m";

    std::cout << "     ";
    for (int col = 1; col <= SIZE; ++col) {
        std::cout << std::setw(CELL_WIDTH) << std::right << col;
    }
    std::cout << "\n";

    std::cout << "    +";
    for (int col = 1; col <= SIZE; ++col) {
        std::cout << std::string(CELL_WIDTH-1, '-') << "+";
    }
    std::cout << "\n";

    for (int row = 0; row < SIZE; ++row) {
        std::cout << std::setw(3) << std::right << row+1 << " |";

        for (int col = 0; col < SIZE; ++col) {
            const auto& cell = grid[row][col];
            char letter = cell.getLetter();
            std::string content = letter ? std::string(1, letter) : " ";

            std::string color;
            if (cell.getWordMultiplier() == 3) color = RED;
            else if (cell.getWordMultiplier() == 2) color = BLUE;
            else if (cell.getLetterMultiplier() == 3) color = PINK;
            else if (cell.getLetterMultiplier() == 2) color = CYAN;
            else if (letter) color = GREEN;
            else color = RESET;

            std::cout << color 
                     << std::setw(CELL_WIDTH-1) << std::right << (" " + content) 
                     << RESET << "|";
        }
        
        std::cout << " " << std::setw(3) << std::left << row+1 << "\n";

        if (row < SIZE-1) {
            std::cout << "    |";
            for (int col = 0; col < SIZE; ++col) {
                std::cout << std::string(CELL_WIDTH-1, '-') << "|";
            }
            std::cout << "\n";
        }
    }

    std::cout << "    +";
    for (int col = 1; col <= SIZE; ++col) {
        std::cout << std::string(CELL_WIDTH-1, '-') << "+";
    }
    std::cout << "\n";

    std::cout << "     ";
    for (int col = 1; col <= SIZE; ++col) {
        std::cout << std::setw(CELL_WIDTH) << std::right << col;
    }
    std::cout << "\n";
}

void board::checkMultipliers(int row, int col) const {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw out_of_range("Invalid tile position");
    }
    cout << "Multiplier value at (" << row << ", " << col << "): " << grid[row][col].getMultiplier() << endl;
    cout<< "Multiplier type at (" << row << ", " << col << "): " << (grid[row][col].getMultiplier() == 1 ? "None" : (grid[row][col].getMultiplier() == 2 ? "Letter" : "Word")) << endl;
}

void board::initializeMultipliers() {
    grid[7][7].setValue(1); // Middle tile (8,8) - 1 point

    // Tripple word (3S) - red fields
    grid[0][0].setMultiplier(3, true);  
    grid[0][14].setMultiplier(3, true);   
    grid[7][0].setMultiplier(3, true);    
    grid[7][14].setMultiplier(3, true);   
    grid[14][0].setMultiplier(3, true);   
    grid[14][14].setMultiplier(3, true); 
    grid[0][7].setMultiplier(3, true);    
    grid[14][7].setMultiplier(3, true);  

    // Double word (2S) - blue fields
    grid[1][5].setMultiplier(2, true);  
    grid[1][9].setMultiplier(2, true);   
    grid[5][5].setMultiplier(2, true);   
    grid[5][9].setMultiplier(2, true);
    grid[9][5].setMultiplier(2, true);   
    grid[9][9].setMultiplier(2, true); 
    grid[13][5].setMultiplier(2, true);    
    grid[13][9].setMultiplier(2, true);
    grid[5][1].setMultiplier(2, true);   
    grid[5][13].setMultiplier(2, true);
    grid[9][13].setMultiplier(2, true);   
    grid[9][1].setMultiplier(2, true);    


    // Middle of the board (8,8) - 2S
    grid[7][7].setMultiplier(2, true);

    // Tripple letter (3L) - pink fields
    grid[1][1].setMultiplier(3, false);   
    grid[2][2].setMultiplier(3, false);   
    grid[3][3].setMultiplier(3, false);    
    grid[4][4].setMultiplier(3, false);    
    grid[10][10].setMultiplier(3, false);  
    grid[11][11].setMultiplier(3, false);  
    grid[12][12].setMultiplier(3, false);  
    grid[13][13].setMultiplier(3, false); 
    grid[13][1].setMultiplier(3, false); 
    grid[12][2].setMultiplier(3, false);  
    grid[11][3].setMultiplier(3, false); 
    grid[10][4].setMultiplier(3, false); 
    grid[1][13].setMultiplier(3, false);  
    grid[2][12].setMultiplier(3, false);  
    grid[3][11].setMultiplier(3, false);  
    grid[4][10].setMultiplier(3, false); 

    // Double letter (2L) - light blue fields
    grid[0][3].setMultiplier(2, false);   
    grid[0][11].setMultiplier(2, false);
    grid[2][6].setMultiplier(2, false);
    grid[2][8].setMultiplier(2, false);
    grid[3][0].setMultiplier(2, false);
    grid[3][7].setMultiplier(2, false);
    grid[3][14].setMultiplier(2, false);
    grid[6][2].setMultiplier(2, false);
    grid[6][6].setMultiplier(2, false);
    grid[6][8].setMultiplier(2, false);
    grid[6][12].setMultiplier(2, false);
    grid[7][3].setMultiplier(2, false);
    grid[7][11].setMultiplier(2, false);
    grid[8][2].setMultiplier(2, false);
    grid[8][6].setMultiplier(2, false);
    grid[8][8].setMultiplier(2, false);
    grid[8][12].setMultiplier(2, false);
    grid[11][0].setMultiplier(2, false);
    grid[11][7].setMultiplier(2, false);
    grid[11][14].setMultiplier(2, false);
    grid[12][6].setMultiplier(2, false);
    grid[12][8].setMultiplier(2, false);
    grid[14][3].setMultiplier(2, false);
    grid[14][11].setMultiplier(2, false);
}

tile& board::getTile(int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        throw out_of_range("Invalid tile position");
    }
    return grid[row][col];
}