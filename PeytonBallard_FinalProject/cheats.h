// this file holds the hidden cheat commands used for presenting the game, they never show up in help
#pragma once
#include <string>
using namespace std;

// declare the prototype function
// runs the cheat if the verb is one, and returns true if it was a cheat
bool doCheat(const string &verb, const string &noun);
