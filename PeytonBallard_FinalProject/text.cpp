// this file holds small string helpers
#include "text.h"
#include <cctype>
#include "types.h"

// this function takes in a string and returns it in all lowercase
string toLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// this function takes in a word and returns only its letters and digits in uppercase, "Bakers," -> "BAKERS"
string cleanWord(const string &w) {
    string r;
    for (char c : w)
        if (isalnum((unsigned char)c)) r += (char)toupper((unsigned char)c);
    return r;
}

// this function reads a whole stream and returns it in "WORD WORD WORD" form, so answers compare cleanly
string normalize(istream &in) {
    string w, result;
    // clean each word and add it to the result with a space between words
    while (in >> w) {
        w = cleanWord(w);
        if (w.empty()) continue;
        if (!result.empty()) result += " ";
        result += w;
    }
    return result;
}

// this function takes in a direction word and returns that direction, or -1 if it isn't one
int directionFromString(const string &s) {
    if (s == "north" || s == "n") return NORTH;
    if (s == "east" || s == "e") return EAST;
    if (s == "south" || s == "s") return SOUTH;
    if (s == "west" || s == "w") return WEST;
    return -1;
}
