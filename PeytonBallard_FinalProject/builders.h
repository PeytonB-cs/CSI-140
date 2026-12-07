// this file holds helpers that keep the world setup in rooms.cpp short and readable
#pragma once
#include "types.h"

// declare the functions that make each kind of item
Item plainItem(string name, string desc, int minState);
Item toolItem(string name, string desc, int minState);
Item fileItem(string name, string desc, int minState, int id, string title, string text);
Item markingItem(string name, string desc, int minState, int slot);
Item doorItem(string name, string desc, int minState, int ending);
Item valveItem(string name, string desc, int minState);
Item switchItem(string name, string desc, int minState, string toState0, string toState1);

// declare the functions that add an extra setting to an item
// starts hidden until something reveals it
Item hide(Item i);
// inspecting it reveals these hidden items ("a,b")
Item revealing(Item i, string names);
// a different description once the room's state is 1
Item withState1Text(Item i, string text);
// SWITCH items, also sets that room opposite
Item linked(Item i, int room);
// using it unlocks one of the room's exits
Item unlocksExit(Item i, int dir);
// using it prints this text, reveals these items, and can flip the room's state
Item withUse(Item i, string text, string reveals, bool flipsState);
// inspecting it kills the player (while the room is in state 0)
Item deadly(Item i, string text, DeathKind kind);
// using it kills the player
Item trap(Item i, string text, DeathKind kind);

// declare the functions that add items and locks to rooms
void addItem(int room, Item item);
void lockExit(Room &r, int dir, string tool, string lockedText, string unlockText, int triesToForce = 0);
