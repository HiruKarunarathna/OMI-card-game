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



#include "game.h"


int computerMove(Player player, int lead, int trump, Card best, int teammate) {
    int low = -1, win = -1;
    for (int i = 0; i < player.cardCount; i++) {
        if (!isValidMove(player, i, lead)) continue;
        int value = player.hand[i].rank + (player.hand[i].suit == trump ? 20 : 0);
        if (low == -1 || value < player.hand[low].rank + (player.hand[low].suit == trump ? 20 : 0)) low = i;
        if (lead != -1 && beats(player.hand[i], best, lead, trump)) {
            if (win == -1 || value < player.hand[win].rank + (player.hand[win].suit == trump ? 20 : 0)) win = i;
        }
    }
    return !teammate && win != -1 ? win : low;
}
