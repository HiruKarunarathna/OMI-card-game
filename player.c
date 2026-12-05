#include "player.h"
#include <stdio.h>



void displayHand(Player player) {
    const char *suits[]={"Clubs","Diamonds","Hearts","Spades"};
    const char *ranks[]={"7","8","9","10","J","Q","K","A"};
	
    for(int i=0;i<player.cardCount;i++) printf("%d. %s %s\n",i+1,ranks[player.hand[i].rank-7],suits[player.hand[i].suit]);
}

int isValidMove(Player player,int index,int leadSuit) {
	
    if(index<0 || index>=player.cardCount) return 0;
	
    if (leadSuit == -1 || player.hand[index].suit == leadSuit) return 1;
	
    for (int i = 0; i < player.cardCount; i++) {
        if (player.hand[i].suit == leadSuit) return 0;
		
    }
	
    return 1;
}
int computerMove(Player player,int leadSuit,int trumpSuit) {
    (void)player; (void)leadSuit; (void)trumpSuit; return -1;
}
