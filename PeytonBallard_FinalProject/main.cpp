//	Author: Peyton - Ballard
//	Class : CSI - 140 - 05
//	Assignment : Final Project - The Rotting Chamber
//	Date Assigned : November 16th, 2026
//	Due Date : December 7th, 2026
//	Description :
//	This program is a text adventure game where the player explores a rotting facility, solves room puzzles, and decodes markings that point to words in clue files the game writes to disk, then spells out one of two endings at a punchcard machine
//	The player uses the commands inspect, take, use, move, recall, create, inventory, save, load, help, and quit
//	Certification of Authenticity :
//	I certify that this is entirely my own work, except where I have given
//	fully - documented references to the work of others.I understand the
//	definition and consequences of plagiarism and acknowledge that the assessor
//	of this assignment may, for the purpose of assessing this assignment :
//	-Reproduce this assignment and provide a copy to another member of
//	academic staff; and /or
//	-Communicate a copy of this assignment to a plagiarism checking
//	service(which may then retain a copy of this assignment on its
//		database for the purpose of future plagiarism checking)

// whats in each file
//   types.h      Item, Lock, Room, the enums, and the room ids
//   state.*      shared game state: the rooms, where the player is
//   text.*       small string helpers
//   puzzle.*     the final puzzle: keys, markings, decoding words from clue files
//   builders.*   helpers that make items and locks
//   rooms.*      every room, item, lock and clue file (edit this to change the world)
//   world.*      finding items, describing the room
//   actions.*    everything the player can do (move, inspect, take, use, recall, create)
//   death.*      dying: ruins clue files, reloads the last save
//   save.*       save and load
//   cheats.*     hidden cheat commands for presenting the game (type "cheats" in the game to list them)
//   main.cpp     the main loop

// how the final puzzle works
//  - "use" on a note writes a clue file (01_..., 02_..., and so on) next to the game
//  - markings give 5-character chunks "FFWWW", the file number then the word number (1-based, punctuation ignored)
//    three white markings also show their word beside the code (see markingHint in puzzle.cpp)
//  - everything written that the player finds (letters, notes, journals, the fixture and breaker notes) is a clue file
//  - 9 white markings spell the good ending, and 5 red markings, all in the exit corridor, spell the bad ending
//  - the player collects words with the "create" command (it writes answer.txt), then uses a punchcard machine
//  - dying ruins every clue file the game has written, in a way that depends on how the player died

#include <iostream>
#include <sstream>
#include <string>
#include "actions.h"
#include "cheats.h"
#include "rooms.h"
#include "save.h"
#include "state.h"
#include "text.h"
#include "world.h"
using namespace std;

// this function prints the list of commands
void showHelp() {
    cout << "Commands: inspect [thing], take [thing], use [thing], move [direction],\n"
         << "          recall white markings, recall red markings, create [words],\n"
         << "          inventory, save, load, help, quit\n";
}

int main() {
    // build the world and print the opening text
    buildWorld();
    cout << "THE ROTTING CHAMBER\n";
    cout << "You wake on cold concrete. You remember the cold, and the dark, and then nothing. The air tastes of rust.\n";
    showHelp();
    describeRoom();

    // run the loop until the player quits
    while (running) {
        // prompt the player and read a line, stop if there is no more input
        cout << "\n> ";
        string line;
        if (!getline(cin, line)) break;

        // split the input into the verb and the rest of the line, so multi word names and word lists work
        istringstream ss(toLower(line));
        string verb, noun;
        ss >> verb;
        getline(ss >> ws, noun);

        // hidden cheat commands for presenting, these never show up in help
        if (doCheat(verb, noun)) continue;

        // use the verb to decide what function to run
        if (verb == "inspect" || verb == "look") doInspect(noun);
        else if (verb == "take") doTake(noun);
        else if (verb == "use") doUse(noun);
        else if (verb == "move" || verb == "go") doMove(noun);
        else if (verb == "recall") doRecall(noun);
        else if (verb == "create") doCreate(noun);
        else if (verb == "inventory" || verb == "inv") doInventory();
        else if (verb == "save") saveGame();
        else if (verb == "load") loadGame();
        else if (verb == "help") showHelp();
        else if (verb == "quit") running = false;
        // invalid input handling
        else if (!verb.empty()) cout << "You can't do that. Type 'help'.\n";
    }

    // print the closing message
    cout << "\nThank you for playing.\n";
    return 0;
}
