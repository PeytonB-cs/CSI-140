// this file holds the game's shared state: the rooms, where the player is, and a few flags
#pragma once
#include "types.h"

// declare the shared variables
extern Room rooms[ROOM_COUNT];
extern int currentRoom;
extern bool running;
// true once the player has made answer.txt with the "create" command
extern bool answerCreated;

// declare the file names
inline const string SAVE_FILE = "savegame.txt";
inline const string ANSWER_FILE = "answer.txt";
