#pragma once 
#include <iostream>
#include <string>

using namespace std;

class dictionary {
    private:
        string word;
        string filename;
    public:
        dictionary(string w, string f) : word(w), filename(f) {} // Constructor to initialize the word and filename
        bool exists(const string& file_name, const string& target); // Function to check if the word exists in the dictionary file
        size_t countLines(ifstream& filename); // Function to count the number of lines in the dictionary file
        string readLine(ifstream& filename, size_t lineNumber); // Read a specific line from the file
        void updateWord(const string& newWord); // Update the word
        string getWord() const; // Get the word
        string getFilename() const; // Get the filename
        void reverseWord(); // Reverse the word
};