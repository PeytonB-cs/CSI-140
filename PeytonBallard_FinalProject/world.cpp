// this file holds the functions that look things up in the world: finding items and describing the room
#include "world.h"
#include <iostream>
#include "state.h"

// this function takes in a name and returns an item the player carries, or one visible in the current room, or nullptr if not found
Item *findItem(const string &name) {
    // check the player's inventory first
    for (int r = 0; r < ROOM_COUNT; r++)
        for (int i = 0; i < rooms[r].itemCount; i++)
            if (rooms[r].items[i].taken && rooms[r].items[i].name == name)
                return &rooms[r].items[i];

    // then check the visible items in the current room
    Room &room = rooms[currentRoom];
    for (int i = 0; i < room.itemCount; i++) {
        Item &it = room.items[i];
        if (!it.taken && !it.hidden && it.name == name && room.state >= it.minState) return &it;
    }
    // allow a shortened name, "breaker" finds "breaker box" and "machine" finds "punchcard machine"
    for (int i = 0; i < room.itemCount; i++) {
        Item &it = room.items[i];
        if (!it.taken && !it.hidden && !name.empty() && room.state >= it.minState &&
            (" " + it.name + " ").find(" " + name + " ") != string::npos) return &it;
    }
    // item not found
    return nullptr;
}

// this function prints the current room's name, description, and the items the player can see
void describeRoom() {
    Room &r = rooms[currentRoom];
    cout << "\n== " << r.name << " ==\n" << r.description[r.state] << "\n";
    // print the safe text once the gas has been shut off
    if (!r.explosive && !r.safeText.empty()) cout << r.safeText << "\n";
    // print every item that is visible
    bool any = false;
    for (int i = 0; i < r.itemCount; i++) {
        Item &it = r.items[i];
        if (it.taken || it.hidden || r.state < it.minState) continue;
        cout << (any ? " " : "You see: ") << "[" << it.name << "]";
        any = true;
    }
    if (any) cout << "\n";
}

// this function takes in a name and makes that hidden item in the current room appear
void revealItem(const string &name) {
    Room &r = rooms[currentRoom];
    for (int i = 0; i < r.itemCount; i++)
        if (r.items[i].name == name) r.items[i].hidden = false;
}
