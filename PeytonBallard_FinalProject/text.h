// this file holds small string helpers
#pragma once
#include <istream>
#include <string>
using namespace std;

// declare the prototype functions
string toLower(string s);
// uppercase letters and digits only, "Bakers," -> "BAKERS"
string cleanWord(const string &w);
// a whole stream as "WORD WORD WORD", so answers compare cleanly
string normalize(istream &in);
// "north"/"n" -> NORTH, or -1
int directionFromString(const string &s);
