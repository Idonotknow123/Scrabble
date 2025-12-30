#include "dictionary.h"
#include <fstream>
#include <algorithm>

bool dictionary::exists(const string& file_name, const string& target) {
    ifstream file(file_name);

    if (!file.is_open()) {
        cerr << "can not open file: " << file_name << endl;
        return false;
    }

    size_t totalLines = countLines(file);
    file.clear();              // reset EOF
    file.seekg(0);             // go back to the beginning of the file

    size_t low = 0;
    size_t high = totalLines - 1;
    /*cout<<"high: "<<high<<endl;
    cout<<"low: "<<low<<endl;*/

    while (low <= high) {
        size_t mid = (low + high)/ 2;
        string midLine = readLine(file, mid);
        /*cout<<"mid: "<<mid<<endl;
        cout<<"midLine: "<<midLine<<endl;*/

        if (midLine == target) {
            return true;
        } else if (midLine < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    //cerr << "W: word not found in dictionary: " << target << endl;
    return false;
}

size_t dictionary::countLines(ifstream& file) {
    size_t lines = 0;
    string line;
    while (getline(file, line)) {
        ++lines;
    }
    return lines;
}

string dictionary::readLine(ifstream& file, size_t lineNumber) {
    file.clear();
    file.seekg(0); // go to the beggining of the file

    string line;
    size_t currentLine = 0;
    while (getline(file, line)) {
        if (currentLine == lineNumber) {
            // deleting \r and \n characters in case they are present
            line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
            return line;
        }
        ++currentLine;
    }
    return "";
}

void dictionary::reverseWord() {
    reverse(word.begin(), word.end());
}

void dictionary::updateWord(const string& newWord) {
    word = newWord;
}
string dictionary::getWord() const {
    return word;
}
string dictionary::getFilename() const {
    return filename;
}