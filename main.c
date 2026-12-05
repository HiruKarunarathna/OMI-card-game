#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"
#include "player.h"
#include "game.h"




int main(void) {
	
	
    Card deck[32];
    Player players[4] = {0};
    const char *suits[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    int choice, trump, index;
    srand((unsigned)time(NULL));
	
    while (1) {
        puts("\n===== OMI GAME =====\n1. Practice deal\n2. Rules\n3. Exit");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 3) break;
        if (choice == 2) {
            puts("Follow the leading suit if possible. Highest trump wins, otherwise highest leading suit wins.");
            continue;
        }
		
        if (choice != 1) { puts("Invalid choice."); continue; }
        for (int i = 0; i < 4; i++) {
            players[i].id = i + 1;
            players[i].cardCount = 0;
        }
		
        initializeDeck(deck);
        shuffleDeck(deck);
        dealFour(deck, players, 0);
        puts("Your first four cards:");
        displayHand(players[0]);
        trump = selectTrump(players[0]);
		
        if (trump == -1) return 0;
        printf("Trump: %s\n", suits[trump]);
        dealFour(deck, players, 16);
		
        while (players[0].cardCount > 0) {
            puts("\nYour cards:");
            displayHand(players[0]);
            printf("Select a card: ");
			
            if (scanf("%d", &index) != 1) return 0;
            index--;
			
            if (!isValidMove(players[0], index, -1)) {
                puts("Invalid card."); continue;
            }
			
			
            printf("Played rank %d, %s\n", players[0].hand[index].rank, suits[players[0].hand[index].suit]);
            for (int i = index; i < players[0].cardCount - 1; i++)
                players[0].hand[i] = players[0].hand[i+1];
            players[0].cardCount--;
           
        }
        puts("Practice complete. Computer turns and scoring are not implemented yet.");
    }
    return 0;
}
