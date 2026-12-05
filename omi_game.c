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

void log_msg(char *text)
{
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp != NULL) {
        fprintf(fp, "%s\n", text);
        fclose(fp);
    }
}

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

int lowest_valid(Card h[], int n)
{
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (is_valid(h, n, i) && (best == -1 || power(h[i]) < power(h[best]))) {
            best = i;
        }
    }
    return best;
}

int cheapest_winner(Card h[], int n)
{
    int w = trick_winner();
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (is_valid(h, n, i) && power(h[i]) > power(trick[w]) &&
            (best == -1 || power(h[i]) < power(h[best]))) {
            best = i;
        }
    }
    return best;
}

int highest_non_trump(Card h[], int n) 
{
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (h[i].suit != trump && (best == -1 || h[i].rank > h[best].rank)) {
            best = i;
        }
    }
    return (best == -1) ? 0 : best;
}

int partner_strategy(Card h[], int n)
{
    if (trick_n == 0) {
        return highest_non_trump(h, n);
    }
    if (trick_player[trick_winner()] % 2 == 0) {  
        return lowest_valid(h, n);
    }
    int win = cheapest_winner(h, n);
    return (win != -1) ? win : lowest_valid(h, n);
}

int opponent_strategy(Card h[], int n, int player)
{
    if (trick_n == 0) {
        return highest_non_trump(h, n);
    }
    if (trick_player[trick_winner()] % 2 == player % 2) { 
        return lowest_valid(h, n);
    }
    int win = cheapest_winner(h, n);
    return (win != -1) ? win : lowest_valid(h, n);
}

void save_partner(Card h[], int n)
{
    FILE *fp = fopen(PARTNER_FILE, "w");
    if (fp == NULL) {
        printf("Cannot open %s\n", PARTNER_FILE);
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d %d\n", h[i].suit, h[i].rank);
    }
    fclose(fp);
}

int load_partner(Card h[])
{
    FILE *fp = fopen(PARTNER_FILE, "r");
    int n = 0;
    if (fp == NULL) {
        printf("Cannot open %s\n", PARTNER_FILE);
        exit(1);
    }
    while (n < 8 && fscanf(fp, "%d %d", &h[n].suit, &h[n].rank) == 2) {
        n++;
    }
    fclose(fp);
    return n;
}

Card partner_move(void)
{
    Card h[8];
    int n = load_partner(h);         
    int i = partner_strategy(h, n);
    Card chosen = h[i];
    remove_card(h, &n, i);         
    save_partner(h, n);            
    return chosen;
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
    save_partner(hands[2], count[2]);
    Card c = partner_move();
    char msg[100];
    sprintf(msg, "Partner leads %s of %s", rank_name[c.rank], suit_name[c.suit]);
    printf("%s\n", msg);
    log_msg(msg);
    printf("Cards left in %s: %d\n", PARTNER_FILE, load_partner(hands[2]));
    return 0;
}
