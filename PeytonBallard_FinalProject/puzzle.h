// this file holds the final puzzle: the keys, the markings, and the clue files they point into
#pragma once
#include "types.h"

// keys are made of 5-character chunks, FF WWW = file number, word number
// good ending: "THE EXIT IS NOT REAL, FIND THE SUNKEN TUNNEL"  (9 words, 9 white markings, one word each)
// bad ending:  "RELEASE THE LOCK, IT'S WAITING"                (5 words, 5 red markings in the exit corridor)
// punctuation is ignored when the player's answer is checked
// changing any clue file text shifts the word numbers, so type "solutions" in the game to check the keys
inline const string GOOD_KEY = "050070102104007040150201406014070120504002018";
inline const string BAD_KEY = "0301208002030140502303023";
inline const int WORD_LEN = 5;
// white markings 0-8
inline const int GOOD_SLOTS = 9;
// red markings 9-13
inline const int BAD_SLOTS = 5;

// declare the prototype functions
// the 5-character chunk a marking shows
string markingKey(int slot);
// the word written beside the code on a few markings, or ""
string markingHint(int slot);
// whether the player has inspected a marking with this slot
bool markingSeen(int slot);
// the text of clue file number id
string fileTextById(int id);
// word number N (1-based) of a clue file
string wordFromFile(int fileId, int wordNumber);
// "05007" "01021" -> "THE EXIT"
string decodeKey(const string &key);
