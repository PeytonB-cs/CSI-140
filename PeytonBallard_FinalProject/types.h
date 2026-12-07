// this file holds the data types the whole game is built from
// Item, Lock and Room describe the world, a new room is added by giving it an id in RoomId below, then filling it in in rooms.cpp
#pragma once
#include <string>
// using namespace std is kept here for simplicity in this project
using namespace std;

// this enum lists the four directions
enum Direction { NORTH, EAST, SOUTH, WEST, DIR_COUNT };

// this enum lists the kinds of items
// PLAIN   = scenery, notes to read, and small interactions (levers, cages, traps)
// TOOL    = can be taken, and flips a room's state or unlocks a door when used in the right room
// FILE    = "use" writes a real file to disk (puzzle clues)
// MARKING = inspecting it stores a key chunk the player can review with "recall"
// DOOR    = a punchcard machine, checks answer.txt
// SWITCH  = "use" toggles the room's state back and forth (the breaker box)
// VALVE   = the two valves in the valve room (logic lives in doValve)
enum ItemKind { KIND_PLAIN, KIND_TOOL, KIND_FILE, KIND_MARKING, KIND_DOOR, KIND_SWITCH, KIND_VALVE };

// this enum lists the ways the player can die, how the player died decides what happens to their clue files
enum DeathKind { DEATH_BURN, DEATH_DROWN, DEATH_TORN, DEATH_PIERCED };

// this struct holds the information for one item
struct Item {
    string name;
    string description;
    // optional, shown instead once the room's state is 1
    string description1;
    // inspecting this makes these hidden items appear ("letter,screwdriver")
    string reveals;
    // not visible or usable until revealed
    bool hidden = false;
    ItemKind kind = KIND_PLAIN;
    // the item can only be seen or used once the room's state is at least this
    int minState = 0;
    bool portable = false;
    // FILE items, the number used in keys (01, 02, ...)
    int fileId = 0;
    string fileName;
    string fileText;
    // SWITCH items, the message when flipping the room to state 0 / state 1
    string switchText[2];
    // SWITCH items, that room's state is set opposite to this room's
    int linkedRoom = -1;
    // PLAIN items, the message when used
    string useText;
    // PLAIN items, the hidden items revealed when used
    string useReveals;
    // PLAIN items, using it sets the room to state 1 (once)
    bool useFlipsState = false;
    // PLAIN items, using it unlocks this exit of the room
    int useUnlocks = -1;
    // if set, inspecting this while the room is in state 0 kills the player
    string deathText;
    // if set, using this kills the player
    string useDeathText;
    DeathKind deathKind = DEATH_TORN;
    // DOOR items, 0 = bad ending key, 1 = good ending key
    int ending = 0;
    // MARKING items, 0-8 = white markings (good key), 9-13 = red markings (bad key)
    int markingSlot = -1;
    // the item is in the player's inventory
    bool taken = false;
    // the marking has been inspected
    bool seen = false;
    // the file has been written to disk
    bool written = false;
};

// declare constants
const int MAX_ITEMS = 10;
// an exit that exists but leads to a room that has not been built yet
const int EXIT_UNBUILT = -2;

// this struct holds one locked exit
// it opens with a tool item, or (if triesToForce > 0) the door simply gives way after that many tries
struct Lock {
    bool locked = false;
    // the item that unlocks it ("" = none)
    string tool;
    int triesToForce = 0;
    int tries = 0;
    string lockedText;
    string unlockText;
};

// this struct holds the information for one room
// every room has two states, 0 and 1 (dark/lit, locked/unlocked, unsolved/solved...)
struct Room {
    string name;
    // one description per state
    string description[2];
    int state = 0;
    // the tool item that flips state 0 -> 1 in this room
    string toolNeeded;
    // shown when the state flips
    string stateChangeText;
    // the hidden item that appears when the state flips
    string revealOnChange;
    // using the lighter here is fatal (the gas)
    bool explosive = false;
    // whether each exit can be found while state == 0
    bool darkExit[DIR_COUNT] = {true, true, true, true};
    // an exit that is blocked while state == 1 (the collapsed corridor)
    int stateBlockedDir = -1;
    string stateBlockedText;
    // shown once explosive is false (the gas has been shut off)
    string safeText;
    // entering this room while state == deathState kills the player
    string deathOnEnter;
    int deathState = 0;
    DeathKind deathKind = DEATH_DROWN;
    // entering this room while the gas is still on kills the player (the furnace)
    string igniteText;
    // a custom message for an exit that never opens
    string blockedText[DIR_COUNT];
    // one possible lock per exit
    Lock locks[DIR_COUNT];
    Item items[MAX_ITEMS];
    int itemCount = 0;
    int exits[DIR_COUNT] = {-1, -1, -1, -1};
};

// this enum gives every room an id, new rooms are added here (before ROOM_COUNT), then built in rooms.cpp
enum RoomId {
    ROOM_CELL, ROOM_BATH, ROOM_GAS, ROOM_DINGY, ROOM_STORAGE,
    ROOM_CATWALK, ROOM_SUBJECT, ROOM_VALVE, ROOM_WARD, ROOM_DARKCELL, ROOM_EXIT, ROOM_TUNNEL, ROOM_PADDED, ROOM_OBSERVE,
    ROOM_CHAPEL, ROOM_RACK, ROOM_LOWER, ROOM_RECORDS, ROOM_OFFICE, ROOM_FURNACE, ROOM_INTERROGATE,
    ROOM_COUNT
};
