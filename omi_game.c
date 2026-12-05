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

int power(Card c)
{
    if (c.suit == trump) return 100 + c.rank;
    if (c.suit == led)   return 50 + c.rank;
    return c.rank;
}

int is_valid(Card h[], int n, int i)
{
    if (trick_n == 0 || h[i].suit == led) {
        return 1;
    }
    for (int k = 0; k < n; k++) {
        if (h[k].suit == led) {
            return 0;   
        }
    }
    return 1;
}

int trick_winner(void)  
{
    int best = 0;
    for (int i = 1; i < trick_n; i++) {
        if (power(trick[i]) > power(trick[best])) {
            best = i;
        }
    }
    return best;
}

int human_move(void)
{
    int choice;
    printf("\nTrump: %s", suit_name[trump]);
    if (trick_n > 0) {
        printf("   Suit led: %s", suit_name[led]);
    }
    printf("\n");
    show_hand();
    while (1) {
        printf("Pick a card number: ");
        if (scanf("%d", &choice) != 1) {
            exit(0);
        }
        if (choice < 1 || choice > count[0]) {
            printf("Invalid number.\n");
        } else if (!is_valid(hands[0], count[0], choice - 1)) {
            printf("You must follow suit (%s).\n", suit_name[led]);
        } else {
            return choice - 1;
        }
    }
}

void setup_deal(void)
{
    create_deck();
    shuffle_deck();
    for (int p = 0; p < 4; p++) {
        count[p] = 0;
    }
    deal_cards(0);
    deal_cards(16);
    for (int p = 0; p < 4; p++) {
        sort_hand(hands[p], count[p]);
    }
}

int main(void)
{
    srand(time(NULL));
    setup_deal();
    trump = choose_trump_computer(0);
    trick_n = 0;
    int idx = human_move();
    printf("You played %s of %s\n", rank_name[hands[0][idx].rank],
           suit_name[hands[0][idx].suit]);
    return 0;
}
