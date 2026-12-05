#include <stdio.h>
#include "game.h"


int selectTrump(Player player) {
    int choice, counts[4] = {0}, best = 0;
    if (player.id == 1) {
        while (1) {
            puts("1. Clubs  2. Diamonds  3. Hearts  4. Spades");
            printf("Select trump: ");
            if (scanf("%d", &choice) == 1) {
                if (choice >= 1 && choice <= 4) return choice - 1;
            }
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (ch == EOF) return -1;
            puts("Invalid choice.");
        }
    }
	
	
    for (int i = 0; i < player.cardCount; i++) counts[player.hand[i].suit]++;
    for (int i = 1; i < 4; i++) if (counts[i] > counts[best]) best = i;
    return best;
}
int determineTrickWinner(Card trick[],int leadSuit,int trumpSuit) {
    (void)trick; (void)leadSuit; (void)trumpSuit; return -1;
}


void updateScore(int tricks,int selector,int *score1,int *score2,int *draw) {
    (void)tricks; (void)selector; (void)score1; (void)score2; (void)draw;
}
