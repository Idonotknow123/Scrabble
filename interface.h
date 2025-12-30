#include <bits/stdc++.h>

using namespace std;

#ifdef _WIN32
//#include <windows.h>
inline void clearScreen() { system("cls"); }
#else
void clearScreen() { system("clear"); }
#endif

class interface
{
    private:
        int time_for_change; // time for each turn in seconds
        const string OUTPUT_COL1 = "\033[92m";
        const string OUTPUT_COL2 = "\033[31m";
        const string RES = "\033[0m";
    public:
        const string getColor1();
        const string getColor2();
        const string removeColor();
        void setInterface(); //initialize time for each turn to 5s
        void displayLogo(); // Function to display the game logo
        void organizeLogo(); // Function to organize the display of the logo and other information
        void addEndlines(int number_of_lines); // Function to add a specified number of new lines
        void addSpaces(int number_of_spaces); // Function to add a specified number of spaces
        void displayHelp(); // Function to display help information
};

