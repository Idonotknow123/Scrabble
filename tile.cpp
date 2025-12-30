#include "tile.h"

using namespace std;

void tile::setMultiplier(int value, bool type) {
    multiplier = value;
    multiplierType = type; // true for word, false for letter
}

int tile::getMultiplier() const { return multiplier; }

int tile::getWordMultiplier() const {
if(multiplierType && (multiplier ==2 || multiplier == 3)) { // if type is word
    return multiplier; // return word multiplier
}
return 1; // return 1 if type is letter

} // return word multiplier if type is word
int tile::getLetterMultiplier() const { 
if(!multiplierType && (multiplier ==2 || multiplier == 3) ) { // if type is letter
    return multiplier; // return letter multiplier
}
return 1; // return 1 if type is word
}