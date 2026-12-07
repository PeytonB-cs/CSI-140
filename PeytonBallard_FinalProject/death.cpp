// this file handles dying: it ruins the player's clue files, then reloads the last save (or ends the game)
#include "death.h"
#include <fstream>
#include <iostream>
#include "save.h"
#include "state.h"

// declare the ruined text for each way of dying, in the same order as DeathKind
static const char *WIPED_TEXT[4] = {
    "A charred note. The paper has burned down to brittle black flakes. Whatever it said is gone.",
    "A soggy note. The paper is a sodden grey pulp and the ink has run into streaks. Nothing can be read.",
    "A torn note. The paper has been ripped into ragged scraps. A few stray letters remain, and none of them make sense.",
    "A pierced note. The paper is riddled with tiny holes. Whatever it said has fallen through them."
};
static const char *WIPED_ADJECTIVE[4] = {"charred", "soggy", "torn", "pierced"};

// this function takes in how the player died and overwrites every clue file the game has written (still in the player's folder) with ruined text
static void wipeFiles(DeathKind kind) {
    int wiped = 0;
    // ruin one file
    auto wipe = [&](const string &fileName) {
        ifstream test(fileName);
        // the file is not in the folder, so there is nothing to ruin
        if (!test) return;
        test.close();
        ofstream out(fileName);
        out << WIPED_TEXT[kind] << "\n";
        wiped++;
    };
    // ruin every clue file that was written, and the solution file
    for (int r = 0; r < ROOM_COUNT; r++)
        for (int i = 0; i < rooms[r].itemCount; i++)
            if (rooms[r].items[i].kind == KIND_FILE && rooms[r].items[i].written) wipe(rooms[r].items[i].fileName);
    if (answerCreated) wipe(ANSWER_FILE);
    // tell the player their notes are ruined
    if (wiped > 0)
        cout << "The notes in your folder are ruined. Every one of them is " << WIPED_ADJECTIVE[kind] << " now.\n";
}

// this function handles trial and error death, it takes in a death message and how the player died,
// ruins the clue files, then reloads the last save if there is one, otherwise the game ends
void die(const string &text, DeathKind kind) {
    // print the death message and ruin the files
    cout << text << "\nYOU DIED.\n";
    wipeFiles(kind);
    // reload the last save, or end the game if there isn't one
    ifstream in(SAVE_FILE);
    if (in) {
        cout << "Reloading your last save...\n";
        in.close();
        loadGame();
    } else {
        cout << "(No save file to return to.)\n";
        running = false;
    }
}
