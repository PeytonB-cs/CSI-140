// this file holds helpers that keep the world setup in rooms.cpp short and readable
#include "builders.h"
#include "state.h"

// this function makes a plain item from a name, a description, and the room state it appears in
Item plainItem(string name, string desc, int minState) {
    Item i; i.name = name; i.description = desc; i.minState = minState;
    return i;
}

// this function makes a tool item, which can be taken and used
Item toolItem(string name, string desc, int minState) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_TOOL; i.portable = true;
    return i;
}

// this function makes a file item, which writes a numbered clue file when used
Item fileItem(string name, string desc, int minState, int id, string title, string text) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_FILE; i.fileId = id; i.fileText = text;
    // build the file name, such as "01_letter.txt"
    i.fileName = (id < 10 ? "0" : "") + to_string(id) + "_" + title + ".txt";
    return i;
}

// this function makes a marking item, which shows the key chunk for its slot
Item markingItem(string name, string desc, int minState, int slot) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_MARKING; i.markingSlot = slot;
    return i;
}

// this function makes a door item, which is a punchcard machine for one of the two endings
Item doorItem(string name, string desc, int minState, int ending) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_DOOR; i.ending = ending;
    return i;
}

// this function makes a valve item for the valve room
Item valveItem(string name, string desc, int minState) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_VALVE;
    return i;
}

// this function makes a switch item, with a message for flipping the room to each state
Item switchItem(string name, string desc, int minState, string toState0, string toState1) {
    Item i = plainItem(name, desc, minState);
    i.kind = KIND_SWITCH; i.switchText[0] = toState0; i.switchText[1] = toState1;
    return i;
}

// these functions take in an item, change one setting on it, and return it
Item hide(Item i) { i.hidden = true; return i; }
Item revealing(Item i, string names) { i.reveals = names; return i; }
Item withState1Text(Item i, string text) { i.description1 = text; return i; }
Item linked(Item i, int room) { i.linkedRoom = room; return i; }
Item unlocksExit(Item i, int dir) { i.useUnlocks = dir; return i; }

// this function takes in an item and gives it use text, the items it reveals when used, and whether it flips the room's state
Item withUse(Item i, string text, string reveals, bool flipsState) {
    i.useText = text; i.useReveals = reveals; i.useFlipsState = flipsState;
    return i;
}

// these functions take in an item and make it kill the player when it is inspected (deadly) or used (trap)
Item deadly(Item i, string text, DeathKind kind) { i.deathText = text; i.deathKind = kind; return i; }
Item trap(Item i, string text, DeathKind kind) { i.useDeathText = text; i.deathKind = kind; return i; }

// this function takes in a room id and an item and adds the item to that room
void addItem(int room, Item item) {
    rooms[room].items[rooms[room].itemCount++] = item;
}

// this function locks one exit of a room, with the tool that opens it, its messages, and how many tries it takes to force
void lockExit(Room &r, int dir, string tool, string lockedText, string unlockText, int triesToForce) {
    Lock &l = r.locks[dir];
    l.locked = true; l.tool = tool; l.lockedText = lockedText; l.unlockText = unlockText; l.triesToForce = triesToForce;
}
