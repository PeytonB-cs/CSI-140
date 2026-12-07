// this file holds everything the player can do
#include "actions.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include "death.h"
#include "puzzle.h"
#include "state.h"
#include "text.h"
#include "world.h"

// this function takes in a direction and moves the player if that way is open
void doMove(const string &dirWord) {
    // turn the word into a direction, invalid input handling
    int d = directionFromString(dirWord);
    if (d == -1) {
        cout << "Move where? (north, east, south, west)\n";
        return;
    }
    Room &r = rooms[currentRoom];
    // check if the exit can't be found in the dark
    if (r.state == 0 && !r.darkExit[d]) {
        cout << "You can't find a way out in the dark."
             << (r.explosive ? " The smell makes you stumble and your head swims." : "") << "\n";
        return;
    }
    // check if the exit is blocked in the room's current state
    if (d == r.stateBlockedDir && r.state == 1) {
        cout << r.stateBlockedText << "\n";
        return;
    }
    // check if the exit is locked, some doors give way after enough tries
    Lock &lk = r.locks[d];
    if (lk.locked) {
        if (lk.triesToForce > 0 && ++lk.tries >= lk.triesToForce) {
            lk.locked = false;
            // the door gives way, and the player goes through
            cout << lk.unlockText << "\n";
        } else {
            cout << lk.lockedText << "\n";
            return;
        }
    }
    // check for a wall or a room that hasn't been built yet
    if (r.exits[d] == -1) {
        cout << (r.blockedText[d].empty() ? "A solid wall blocks the way." : r.blockedText[d]) << "\n";
        return;
    }
    if (r.exits[d] == EXIT_UNBUILT) {
        cout << "(This way hasn't been built yet.)\n";
        return;
    }
    // check if entering the next room kills the player
    Room &dest = rooms[r.exits[d]];
    if (!dest.deathOnEnter.empty() && dest.state == dest.deathState) {
        die(dest.deathOnEnter, dest.deathKind);
        return;
    }
    if (!dest.igniteText.empty() && rooms[ROOM_GAS].explosive) {
        die(dest.igniteText, DEATH_BURN);
        return;
    }
    // move to the new room and describe it
    currentRoom = r.exits[d];
    describeRoom();
}

// this function takes in a name and describes that item, which can reveal hidden items, record a marking, or kill the player
void doInspect(const string &noun) {
    // with no target, describe the room again
    if (noun.empty()) {
        describeRoom();
        return;
    }
    // find the item, invalid input handling
    Item *it = findItem(noun);
    if (!it) {
        cout << "You don't see that here.\n";
        return;
    }
    // some items kill the player when inspected while the room is in state 0
    if (!it->deathText.empty() && rooms[currentRoom].state == 0) {
        cout << it->description << "\n";
        die(it->deathText, it->deathKind);
        return;
    }
    // print the description, using the state 1 text if the item has one
    bool useAlt = rooms[currentRoom].state == 1 && !it->description1.empty();
    cout << (useAlt ? it->description1 : it->description) << "\n";
    // reveal any hidden items this item points to
    if (!it->reveals.empty()) {
        istringstream names(it->reveals);
        string n;
        while (getline(names, n, ',')) revealItem(n);
    }
    // markings print their key chunk and are marked as seen
    if (it->kind == KIND_MARKING) {
        cout << "It reads: " << markingKey(it->markingSlot);
        string hint = markingHint(it->markingSlot);
        if (!hint.empty()) cout << " " << hint;
        cout << "\n";
        it->seen = true;
    }
}

// this function takes in a name and puts that item in the player's inventory if it can be taken
void doTake(const string &noun) {
    // check that the item is here and can be taken, then take it
    Item *it = findItem(noun);
    if (!it) cout << "You don't see that here.\n";
    else if (it->taken) cout << "You already have it.\n";
    else if (!it->portable) cout << "You can't take that.\n";
    else {
        it->taken = true;
        cout << "Taken: " << it->name << ".\n";
    }
}

// this function prints every item the player is carrying
void doInventory() {
    bool any = false;
    // check every item in every room for ones the player has taken
    for (int r = 0; r < ROOM_COUNT; r++)
        for (int i = 0; i < rooms[r].itemCount; i++)
            if (rooms[r].items[i].taken) {
                cout << (any ? ", " : "You are carrying: ") << rooms[r].items[i].name;
                any = true;
            }
    cout << (any ? "\n" : "You are carrying nothing.\n");
}

// this function takes in the first slot, how many markings to show, and their colour, then prints those markings
static void showMarkings(int firstSlot, int count, const string &colour) {
    cout << "\nYou close your eyes and recall the " << colour << " markings.\n";
    // print each marking's key chunk, or question marks if it hasn't been seen
    for (int i = 0; i < count; i++) {
        int slot = firstSlot + i;
        cout << "  " << i + 1 << ": ";
        if (!markingSeen(slot)) cout << string(WORD_LEN, '?');
        else {
            cout << markingKey(slot);
            string hint = markingHint(slot);
            if (!hint.empty()) cout << " " << hint;
        }
        cout << "\n";
    }
}

// this function takes in "white markings" or "red markings" and prints that set of markings
void doRecall(const string &which) {
    if (which.rfind("white", 0) == 0) showMarkings(0, GOOD_SLOTS, "white");
    else if (which.rfind("red", 0) == 0) showMarkings(GOOD_SLOTS, BAD_SLOTS, "red");
    else cout << "Recall which? Type 'recall white markings' or 'recall red markings'.\n";
}

// this function prints what is currently written in the solution file
static void showAnswerFile() {
    // check that the file exists
    ifstream in(ANSWER_FILE);
    if (!in) {
        cout << "Your solution file is empty.\n";
        return;
    }
    // read every line into one string and print it
    string line, all;
    while (getline(in, line)) all += line + " ";
    cout << "Your solution file reads: \"" << all << "\"\n";
}

// this function handles "create <words>", which adds words to answer.txt, and "create clear", which starts it over
void doCreate(const string &words) {
    // with no words, print how to use the command and what the file says
    if (words.empty()) {
        cout << "Usage: create <words>  (adds those words to your solution file, answer.txt)\n"
             << "       create clear    (starts the solution file over)\n";
        showAnswerFile();
        return;
    }
    // wipe the file and start over
    if (words == "clear") {
        ofstream out(ANSWER_FILE);
        answerCreated = true;
        cout << "You wipe your solution file clean.\n";
        return;
    }
    // add the words to the end of the file
    ofstream out(ANSWER_FILE, ios::app);
    out << words << " ";
    out.close();
    answerCreated = true;
    cout << "Added to your solution file.\n";
    showAnswerFile();
}

// this function takes in a punchcard machine and checks the solution file against that machine's key, a match ends the game
static void checkAnswerFile(const Item &machine) {
    // check that the file exists
    ifstream in(ANSWER_FILE);
    if (!in) {
        cout << "The slot stays empty. Use 'create' to write your words into your solution file, then try again.\n";
        return;
    }
    // read the answer and decode the words this machine expects
    string answer = normalize(in);
    bool good = machine.ending == 1;
    string expected = decodeKey(good ? GOOD_KEY : BAD_KEY);

    // print the ending and end the game if the answer matches
    if (!expected.empty() && answer == expected) {
        if (good) {
            cout << "\nThe machine chatters, and a panel in the wall slides aside. Beyond it a staircase of pale light climbs through "
                    "the dark, each step shimmering like water. At the top stands a golden gate, already open, and the air smells of "
                    "rain and warm bread.\n";
        } else {
            cout << "\nThe lock releases with a sound like a breath let go. The door opens onto a sky the colour of embers. "
                    "Dark mountains burn on the horizon above plains of yellow sulfur, and the air tastes of ash. "
                    "Far off, something turns its head toward you.\n";
        }
        running = false;
    } else {
        cout << "The machine whirs, hesitates, and spits the paper back out. Wrong.\n";
    }
}

// this function takes in one of the two valves in the valve room and turns it
// the gas valve only turns after the pressure valve is released
static void doValve(const Item &valve) {
    Room &tunnel = rooms[ROOM_TUNNEL];
    Room &gas = rooms[ROOM_GAS];
    // the pressure valve
    if (valve.name == "pressure valve") {
        if (tunnel.state == 1) {
            cout << "The pressure valve is already open.\n";
        } else {
            // the submerged tunnel drains...
            tunnel.state = 1;
            // ...into the lower cells, which flood...
            rooms[ROOM_LOWER].state = 1;
            // ...and the dingy corridor above them collapses
            rooms[ROOM_DINGY].state = 1;
            cout << "You haul the lever down. The pipes shudder, and somewhere far below water thunders as the submerged tunnel "
                    "drains. The whole facility groans. Far above you, something heavy gives way and falls.\n";
        }
    } else {
        // the gas valve
        if (tunnel.state == 0) {
            cout << "The wheel won't budge. The pressure in the line is too high. Something else has to be released first.\n";
        } else if (!gas.explosive) {
            cout << "The gas is already shut off.\n";
        } else {
            gas.explosive = false;
            cout << "You crank the wheel until it locks. The hiss in the pipes dies away.\n";
        }
    }
}

// this function takes in a room and a tool and returns the locked exit that tool opens, or -1 if none
static int lockFor(const Room &r, const string &tool) {
    for (int d = 0; d < DIR_COUNT; d++)
        if (r.locks[d].locked && !r.locks[d].tool.empty() && r.locks[d].tool == tool) return d;
    return -1;
}

// this function takes in a name and uses that item, what happens depends on the kind of item
void doUse(const string &noun) {
    // find the item, invalid input handling
    Item *it = findItem(noun);
    if (!it) {
        cout << "You don't see that here.\n";
        return;
    }

    // use the kind of item to decide what happens
    switch (it->kind) {
    case KIND_TOOL: {
        // tools have to be picked up first
        if (!it->taken) {
            cout << "Pick it up first.\n";
            break;
        }
        // the lighter is fatal in the gas room, otherwise the tool opens a lock or changes the room's state
        Room &r = rooms[currentRoom];
        if (r.explosive && it->name == "lighter") {
            die("You flick the lighter. The sweet air ignites in a flash of white heat.", DEATH_BURN);
        } else if (lockFor(r, it->name) != -1) {
            Lock &lk = r.locks[lockFor(r, it->name)];
            lk.locked = false;
            cout << lk.unlockText << "\n";
        } else if (r.toolNeeded == it->name && r.state == 0) {
            r.state = 1;
            cout << r.stateChangeText << "\n";
            if (!r.revealOnChange.empty()) revealItem(r.revealOnChange);
        } else if (r.toolNeeded == it->name) {
            cout << "There's nothing more to do with it here.\n";
        } else {
            cout << "Nothing happens.\n";
        }
        break;
    }
    case KIND_FILE: {
        // write the clue file next to the game
        ofstream out(it->fileName);
        out << it->fileText;
        out.close();
        it->written = true;
        cout << "A file appears next to the game: " << it->fileName << ". Open it.\n";
        break;
    }
    case KIND_DOOR:
        // check the solution file at a punchcard machine
        checkAnswerFile(*it);
        break;
    case KIND_VALVE:
        // turn a valve
        doValve(*it);
        break;
    case KIND_SWITCH: {
        // flip this room's state, and set the linked room to the opposite
        Room &r = rooms[currentRoom];
        r.state = 1 - r.state;
        if (it->linkedRoom >= 0) rooms[it->linkedRoom].state = 1 - r.state;
        cout << it->switchText[r.state] << "\n";
        break;
    }
    default:
        // plain items can kill the player, do nothing, or print their use text and change the room
        if (!it->useDeathText.empty()) {
            die(it->useDeathText, it->deathKind);
        } else if (it->useText.empty()) {
            cout << "Nothing happens.\n";
        } else if (it->useFlipsState && rooms[currentRoom].state == 1) {
            cout << "There's nothing more to do with it.\n";
        } else if (it->useUnlocks != -1 && !rooms[currentRoom].locks[it->useUnlocks].locked) {
            cout << "There's nothing more to do with it.\n";
        } else {
            cout << it->useText << "\n";
            if (it->useFlipsState) rooms[currentRoom].state = 1;
            if (it->useUnlocks != -1) rooms[currentRoom].locks[it->useUnlocks].locked = false;
            istringstream names(it->useReveals);
            string n;
            while (getline(names, n, ',')) revealItem(n);
        }
    }
}
