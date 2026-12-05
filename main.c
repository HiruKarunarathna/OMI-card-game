#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"
#include "player.h"
#include "game.h"
#include "file.h"
int main(void) {
    Card deck[32]; Player players[4]={0};
    srand((unsigned)time(NULL));
    for(int i=0;i<4;i++) players[i].id=i+1;
    initializeDeck(deck); shuffleDeck(deck);
    dealFour(deck,players,0);
    puts("First four cards:"); displayHand(players[0]);
   
   
    dealFour(deck,players,16);
    puts("Full hand (distribution demonstration):"); displayHand(players[0]);
    
	
    puts("Starter demonstration complete. Game logic is not implemented yet.");
    return 0;
}
