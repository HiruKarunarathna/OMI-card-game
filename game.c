#include <stdio.h>
#include "game.h"



int selectTrump(Player player) {
    int choice, counts[4] = {0}, best = 0;
    if (player.id == 1) {
        while (1) {
            puts("1. Clubs  2. Diamonds  3. Hearts  4. Spades");
            printf("Select trump: ");
            if (scanf("%d", &choice) == 1) {
                if (choice >= 1 && choice <= 4) { int c; while ((c=getchar()) != '\n' && c != EOF) {} return choice - 1; }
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


int beats(Card a, Card b, int lead, int trump) {
    if (a.suit == b.suit) return a.rank > b.rank;
    if (a.suit == trump) return 1;
    if (b.suit == trump) return 0;
    return a.suit == lead;
}


int determineTrickWinner(Card trick[], int lead, int trump) {
    int best = 0;
    for (int i = 1; i < 4; i++)
        if (beats(trick[i], trick[best], lead, trump)) best = i;
    return best;
}


void updateScore(int tricks, int selector, int *score1, int *score2, int *draw) {
    if (tricks == 4) { *draw = 1; return; }
    int winner = tricks > 4 ? 0 : 1;
    int points = (*draw || winner != selector % 2) ? 2 : 1;
    if (winner == 0) *score1 += points;
    else *score2 += points;
    *draw = 0;
}
