// this file holds the functions that look things up in the world: finding items and describing the room
#pragma once
#include "types.h"

// declare the prototype functions
// an item the player carries, or one visible in the current room
Item *findItem(const string &name);
// prints the current room and the items the player can see
void describeRoom();
// makes a hidden item in the current room appear
void revealItem(const string &name);
