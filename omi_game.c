
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PARTNER_FILE "partner_cards.txt"
#define LOG_FILE     "omi_log.txt"

typedef struct {
    int suit;   
    int rank;  
} Card;

char *suit_name[4] = {"Clubs", "Diamonds", "Hearts", "Spades"};
char *rank_name[8] = {"7", "8", "9", "10", "J", "Q", "K", "A"};


Card deck[32];
Card hands[4][8];
int  count[4];
int  trump;
Card trick[4];        
int  trick_player[4];   
int  trick_n;          
int  led;               


int main(void)
{
    printf("=== OMI === You (P1) + Partner (P3) vs Opponents (P2, P4)\n");
    printf("First team to 10 points wins.\n");
    return 0;
}
