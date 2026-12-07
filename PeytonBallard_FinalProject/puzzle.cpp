// this file decodes keys into words and tracks which markings the player has seen
#include "puzzle.h"
#include <sstream>
#include "state.h"
#include "text.h"

// this function takes in a marking slot and returns the 5-character key chunk that marking shows
string markingKey(int slot) {
    // white markings come from the good key, red markings from the bad key
    if (slot < GOOD_SLOTS) return GOOD_KEY.substr(slot * WORD_LEN, WORD_LEN);
    return BAD_KEY.substr((slot - GOOD_SLOTS) * WORD_LEN, WORD_LEN);
}

// this function takes in a marking slot and returns the word written beside its code, or "" for most markings
// three white markings (slots 0, 3 and 7) have their word written beside the code
// the word is taken from the clue files, so it stays correct if they are edited
string markingHint(int slot) {
    if (slot != 0 && slot != 3 && slot != 7) return "";
    // split the chunk into the file number and word number and look up the word
    string key = markingKey(slot);
    return wordFromFile(stoi(key.substr(0, 2)), stoi(key.substr(2, 3)));
}

// this function takes in a marking slot and returns true if the player has inspected a marking with that slot
bool markingSeen(int slot) {
    for (int r = 0; r < ROOM_COUNT; r++)
        for (int i = 0; i < rooms[r].itemCount; i++)
            if (rooms[r].items[i].markingSlot == slot && rooms[r].items[i].seen) return true;
    return false;
}

// this function takes in a clue file number and returns that file's text, or "" if it isn't found
string fileTextById(int id) {
    for (int r = 0; r < ROOM_COUNT; r++)
        for (int i = 0; i < rooms[r].itemCount; i++)
            if (rooms[r].items[i].kind == KIND_FILE && rooms[r].items[i].fileId == id)
                return rooms[r].items[i].fileText;
    return "";
}

// this function takes in a clue file number and a word number (1-based) and returns that word, or "" if it isn't found
string wordFromFile(int fileId, int wordNumber) {
    istringstream ss(fileTextById(fileId));
    string w;
    int count = 0;
    // count the words, skipping anything that is only punctuation
    while (ss >> w) {
        w = cleanWord(w);
        if (w.empty()) continue;
        if (++count == wordNumber) return w;
    }
    // word not found
    return "";
}

// this function takes in a key and decodes it into words, "05007" "01021" -> "THE EXIT"
string decodeKey(const string &key) {
    string result;
    // read each 5-character chunk as a file number and word number, and add that word to the result
    for (size_t i = 0; i + WORD_LEN <= key.size(); i += WORD_LEN) {
        int file = stoi(key.substr(i, 2));
        int word = stoi(key.substr(i + 2, 3));
        if (!result.empty()) result += " ";
        result += wordFromFile(file, word);
    }
    return result;
}
