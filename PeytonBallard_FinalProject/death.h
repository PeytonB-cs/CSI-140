// this file handles dying: it ruins the player's clue files, then reloads the last save (or ends the game)
#pragma once
#include "types.h"

// declare the prototype function
void die(const string &text, DeathKind kind);
