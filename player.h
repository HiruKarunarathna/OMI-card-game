#ifndef PLAYER_H
#define PLAYER_H

#include "deck.h"

void displayHand(Player player);
int isValidMove(Player player, int index, int leadSuit);
int computerMove(Player player, int leadSuit, int trumpSuit, Card best, int teammate);

#endif
