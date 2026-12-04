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

void create_deck(void)
{
    int k = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 8; r++) {
            deck[k].suit = s;
            deck[k].rank = r;
            k++;
        }
    }
}

void shuffle_deck(void)
{
    for (int i = 31; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int main(void)
{
    srand(time(NULL));
    create_deck();
    shuffle_deck();
    printf("Shuffled deck:\n");
    for (int i = 0; i < 32; i++) {
        printf("%2d: %s of %s\n", i + 1, rank_name[deck[i].rank],
               suit_name[deck[i].suit]);
    }
    return 0;
}
