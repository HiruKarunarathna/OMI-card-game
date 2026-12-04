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

void deal_cards(int start)
{
    int pos = start;
    for (int p = 0; p < 4; p++) {
        for (int i = 0; i < 4; i++) {
            hands[p][count[p]] = deck[pos];
            count[p]++;
            pos++;
        }
    }
}

void sort_hand(Card h[], int n)   
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int a = h[j].suit * 10 + h[j].rank;
            int b = h[j + 1].suit * 10 + h[j + 1].rank;
            if (a > b) {
                Card temp = h[j];
                h[j] = h[j + 1];
                h[j + 1] = temp;
            }
        }
    }
}

void show_hand(void)
{
    printf("Your cards:\n");
    for (int i = 0; i < count[0]; i++) {
        printf("  %d) %s of %s\n", i + 1, rank_name[hands[0][i].rank],
               suit_name[hands[0][i].suit]);
    }
}

void remove_card(Card h[], int *n, int idx)
{
    for (int i = idx; i < *n - 1; i++) {
        h[i] = h[i + 1];
    }
    (*n)--;
}

int choose_trump_human(void)
{
    int choice;
    show_hand();
    do {
        printf("Choose trump: 1)Clubs 2)Diamonds 3)Hearts 4)Spades : ");
        if (scanf("%d", &choice) != 1) {
            exit(0);
        }
    } while (choice < 1 || choice > 4);
    return choice - 1;
}

int choose_trump_computer(int p)   
{
    int suits[4] = {0, 0, 0, 0};
    int best = 0;
    for (int i = 0; i < count[p]; i++) {
        suits[hands[p][i].suit]++;
    }
    for (int s = 1; s < 4; s++) {
        if (suits[s] > suits[best]) {
            best = s;
        }
    }
    return best;
}

int main(void)
{
    srand(time(NULL));
    create_deck();
    shuffle_deck();
    for (int p = 0; p < 4; p++) {
        count[p] = 0;
    }
    deal_cards(0);
    sort_hand(hands[0], count[0]);
    trump = choose_trump_human();
    printf("Trump is %s\n", suit_name[trump]);
    printf("Player 2 would choose: %s\n", suit_name[choose_trump_computer(1)]);
    deal_cards(16);
    sort_hand(hands[0], count[0]);
    show_hand();
    return 0;
}
