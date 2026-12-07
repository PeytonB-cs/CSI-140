// this file holds the hidden cheat commands used for presenting the game, they never show up in help
// type "cheats" in the game to list them
#include "cheats.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include "actions.h"
#include "puzzle.h"
#include "state.h"
#include "text.h"
#include "world.h"

// this function prints the list of cheats
static void showCheats() {
    cout << "Cheats (hidden from help):\n"
         << "  goto [room]            - jump to a room by name or number (alone = list the rooms)\n"
         << "  setstate [room] [0/1]  - set a room's state (dark/lit, dry/flooded, unsolved/solved)\n"
         << "  giveall                - carry every tool in the game\n"
         << "  unlockall              - unlock every locked door\n"
         << "  gasoff                 - shut off the gas (the lighter is safe, the furnace room opens)\n"
         << "  allmarkings            - remember every marking, then use recall to see them\n"
         << "  allclues               - write every clue file next to the game\n"
         << "  solutions              - print the words for both endings\n"
         << "  ending good            - write the good answer and play the good ending\n"
         << "  ending bad             - write the bad answer and play the bad ending\n";
}

// this function prints every room with its number
static void listRooms() {
    cout << "Rooms:\n";
    for (int r = 0; r < ROOM_COUNT; r++)
        cout << "  " << r << ": " << rooms[r].name << "\n";
}

// this function takes in a room number or part of a room's name and returns that room's id, or -1 if not found
static int findRoom(const string &text) {
    // invalid input handling
    if (text.empty()) return -1;

    // a number picks the room by its id
    bool isNumber = text.size() <= 3;
    for (char c : text)
        if (!isdigit((unsigned char)c)) isNumber = false;
    if (isNumber) {
        int id = stoi(text);
        return (id >= 0 && id < ROOM_COUNT) ? id : -1;
    }

    // check for an exact name first, so "cell" finds the cell and not the pitch black cell
    for (int r = 0; r < ROOM_COUNT; r++) {
        string name = toLower(rooms[r].name);
        if (name == text || name == "the " + text) return r;
    }
    // then check for part of a name, so "chapel" finds the chapel
    for (int r = 0; r < ROOM_COUNT; r++)
        if (toLower(rooms[r].name).find(text) != string::npos) return r;

    // room not found
    return -1;
}

// this function takes in which ending to play, writes the right answer to the solution file,
// moves the player to that ending's punchcard machine, and uses it
static void playEnding(bool good) {
    // write the answer into the solution file, the same way the create command does
    string answer = decodeKey(good ? GOOD_KEY : BAD_KEY);
    ofstream out(ANSWER_FILE);
    out << answer << " ";
    out.close();
    answerCreated = true;
    cout << "(cheat) Your solution file now reads: \"" << answer << "\"\n";

    // the good machine is in the submerged tunnel, which has to be drained before the machine can be seen
    if (good) rooms[ROOM_TUNNEL].state = 1;
    currentRoom = good ? ROOM_TUNNEL : ROOM_EXIT;
    describeRoom();

    // use the machine, which checks the answer, plays the ending, and ends the game
    cout << "\n> use punchcard machine\n";
    doUse("punchcard machine");
}

// this function takes in the verb and the rest of the input, runs the cheat if the verb is one,
// and returns true if it was a cheat so the main loop skips its normal commands
bool doCheat(const string &verb, const string &noun) {
    if (verb == "cheats") {
        showCheats();
    } else if (verb == "goto") {
        // with no room, list the rooms
        if (noun.empty()) {
            listRooms();
            return true;
        }
        // jump to the room without any of the checks for locks or deaths
        int room = findRoom(noun);
        if (room == -1) {
            cout << "(cheat) No room matches \"" << noun << "\". Type 'goto' to list the rooms.\n";
        } else {
            currentRoom = room;
            describeRoom();
        }
    } else if (verb == "setstate") {
        // split the input into the room and the state, the state is the last word
        size_t space = noun.rfind(' ');
        int room = -1;
        string newState;
        if (space != string::npos) {
            room = findRoom(noun.substr(0, space));
            newState = noun.substr(space + 1);
        }
        // invalid input handling
        if (room == -1 || (newState != "0" && newState != "1")) {
            cout << "(cheat) Usage: setstate [room name or number] [0 or 1]\n";
        } else {
            rooms[room].state = (newState == "1") ? 1 : 0;
            cout << "(cheat) " << rooms[room].name << " is now in state " << newState << ".\n";
            if (room == currentRoom) describeRoom();
        }
    } else if (verb == "giveall") {
        // give the player every tool in the game
        for (int r = 0; r < ROOM_COUNT; r++)
            for (int i = 0; i < rooms[r].itemCount; i++)
                if (rooms[r].items[i].kind == KIND_TOOL) rooms[r].items[i].taken = true;
        doInventory();
    } else if (verb == "unlockall") {
        // unlock every exit in every room
        for (int r = 0; r < ROOM_COUNT; r++)
            for (int d = 0; d < DIR_COUNT; d++) rooms[r].locks[d].locked = false;
        cout << "(cheat) Every locked door is now open.\n";
    } else if (verb == "gasoff") {
        // shut off the gas, the same as turning the gas valve
        rooms[ROOM_GAS].explosive = false;
        cout << "(cheat) The gas is shut off. The lighter is safe now, and the furnace room can be entered.\n";
    } else if (verb == "allmarkings") {
        // mark every marking as seen so recall shows all of them
        for (int r = 0; r < ROOM_COUNT; r++)
            for (int i = 0; i < rooms[r].itemCount; i++)
                if (rooms[r].items[i].kind == KIND_MARKING) rooms[r].items[i].seen = true;
        cout << "(cheat) You remember every marking. Type 'recall white markings' or 'recall red markings'.\n";
    } else if (verb == "allclues") {
        // write every clue file next to the game, the same way using a note does
        cout << "(cheat) These clue files appear next to the game:\n";
        for (int r = 0; r < ROOM_COUNT; r++)
            for (int i = 0; i < rooms[r].itemCount; i++) {
                Item &it = rooms[r].items[i];
                if (it.kind != KIND_FILE) continue;
                ofstream out(it.fileName);
                out << it.fileText;
                out.close();
                it.written = true;
                cout << "  " << it.fileName << "\n";
            }
    } else if (verb == "solutions") {
        // print the words for both endings
        cout << "GOOD: " << decodeKey(GOOD_KEY) << " | BAD: " << decodeKey(BAD_KEY) << "\n";
    } else if (verb == "ending") {
        // play the ending that was asked for
        if (noun == "good") playEnding(true);
        else if (noun == "bad") playEnding(false);
        else cout << "(cheat) Type 'ending good' or 'ending bad'.\n";
    } else {
        // not a cheat
        return false;
    }
    return true;
}
