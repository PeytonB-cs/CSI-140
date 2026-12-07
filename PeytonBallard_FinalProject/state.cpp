// this file defines the game's shared state
#include "state.h"

// define the shared variables
Room rooms[ROOM_COUNT];
int currentRoom = 0;
bool running = true;
bool answerCreated = false;
