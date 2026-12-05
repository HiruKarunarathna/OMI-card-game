#ifndef DECK_H
#define DECK_H



typedef struct { int suit; int rank; } Card;
typedef struct { Card hand[8]; int cardCount; int id; } Player;


void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealFour(Card deck[], Player players[], int offset);


#endif
