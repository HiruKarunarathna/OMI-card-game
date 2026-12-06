#ifndef GAME_H
#define GAME_H
#include "deck.h"

int beats(Card a, Card b, int lead, int trump);
int selectTrump(Player player);
int determineTrickWinner(Card trick[],int leadSuit,int trumpSuit);
void updateScore(int tricks,int selector,int *score1,int *score2,int *draw);


#endif