// this file handles saving and loading the game (File I/O)
#include "save.h"
#include <fstream>
#include <iostream>
#include "state.h"
#include "world.h"

// this function writes the current room, every room's state, its locks, and every item's flags to the save file
void saveGame() {
    ofstream out(SAVE_FILE);
    out << currentRoom << " " << answerCreated << "\n";
    // write one line per room, then one line per item in that room
    for (int r = 0; r < ROOM_COUNT; r++) {
        out << rooms[r].state << " " << rooms[r].explosive;
        for (int d = 0; d < DIR_COUNT; d++) out << " " << rooms[r].locks[d].locked << " " << rooms[r].locks[d].tries;
        out << "\n";
        for (int i = 0; i < rooms[r].itemCount; i++) {
            Item &it = rooms[r].items[i];
            out << it.taken << " " << it.seen << " " << it.written << " " << it.hidden << "\n";
        }
    }
    cout << "Game saved.\n";
}

// this function reads the save file back into the game, in the same order saveGame wrote it, then describes the room
void loadGame() {
    // check that there is a save file
    ifstream in(SAVE_FILE);
    if (!in) {
        cout << "No save file found.\n";
        return;
    }
    // read the rooms and items back in
    in >> currentRoom >> answerCreated;
    for (int r = 0; r < ROOM_COUNT; r++) {
        in >> rooms[r].state >> rooms[r].explosive;
        for (int d = 0; d < DIR_COUNT; d++) in >> rooms[r].locks[d].locked >> rooms[r].locks[d].tries;
        for (int i = 0; i < rooms[r].itemCount; i++) {
            Item &it = rooms[r].items[i];
            in >> it.taken >> it.seen >> it.written >> it.hidden;
        }
    }
    cout << "Game loaded.\n";
    describeRoom();
}
