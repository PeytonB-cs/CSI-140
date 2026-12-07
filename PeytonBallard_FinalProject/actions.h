// this file holds everything the player can do, main.cpp calls one of these for each command
#pragma once
#include <string>
using namespace std;

// declare the prototype functions
void doMove(const string &dirWord);
void doInspect(const string &noun);
void doTake(const string &noun);
void doUse(const string &noun);
void doInventory();
// takes in "white markings" or "red markings"
void doRecall(const string &which);
// adds words to the solution file (answer.txt)
void doCreate(const string &words);
