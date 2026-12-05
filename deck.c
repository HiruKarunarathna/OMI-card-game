#include "deck.h"
#include <stdlib.h>


void initializeDeck(Card deck[]) {
    int i=0;
    for(int s=0;s<4;s++) for(int r=7;r<=14;r++) {
        deck[i].suit=s; deck[i++].rank=r;
    }
}


void shuffleDeck(Card deck[]) {
    for(int i=31;i>0;i--) {
        int j=rand()%(i+1); Card temp=deck[i]; deck[i]=deck[j]; deck[j]=temp;
    }
}


void dealFour(Card deck[], Player players[], int offset) {
    for(int p=0;p<4;p++) for(int c=0;c<4;c++) {
        players[p].hand[players[p].cardCount++]=deck[offset+p*4+c];
    }
}
