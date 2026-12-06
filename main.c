#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"
#include "player.h"
#include "game.h"
#include "file.h"



const char *suits[]={"Clubs","Diamonds","Hearts","Spades"};
const char *ranks[]={"7","8","9","10","J","Q","K","A"};
void report(char *message) {
    puts(message);
    if(!logMessage(message)) { puts("Cannot write game log."); exit(1); }
}
int readChoice(void) {
    int n, ch;
    int result=scanf("%d",&n);
    if(result==EOF) exit(0);
    while((ch=getchar())!='\n' && ch!=EOF) {}
    return result==1?n:-1;
}
void match(void) {
    Card deck[32], trick[4];
    Player p[4]={0};
    int s1=0,s2=0,draw=0,selector=0,deal=0;
    char msg[160];
    report("===== MATCH START =====");
	
    while(s1<10 && s2<10) {
        for(int i=0;i<4;i++){p[i].id=i+1;p[i].cardCount=0;}
        initializeDeck(deck); shuffleDeck(deck); dealFour(deck,p,0);
        sprintf(msg,"\nDeal %d - Trump selector: Player %d",++deal,selector+1); report(msg);
        puts("Your first four cards:"); displayHand(p[0]);
        int trump=selectTrump(p[selector]);
		
        if(trump<0) return;
        sprintf(msg,"Trump: %s",suits[trump]);report(msg);
        dealFour(deck,p,16);
		
        if(!savePartner(p[2])) {puts("Partner file error.");return;}
        int leader=selector, tricks=0;
		
        for(int t=0;t<8;t++) {
            sprintf(msg,"\n===== TRICK %d =====",t+1);report(msg);
            int lead=-1,best=0;
			
            for(int k=0;k<4;k++) {
                int who=(leader+k)%4,index;
                if(who==2 && !loadPartner(&p[2])) {puts("Partner file error.");return;}
                if(who==0) {
                    do {
                        if(lead!=-1) printf("Leading suit: %s\n",suits[lead]);
                        displayHand(p[0]);printf("Select a card: ");index=readChoice()-1;
                        if(!isValidMove(p[0],index,lead)) puts("Invalid card. Follow the leading suit if possible.");
                    } while(!isValidMove(p[0],index,lead));
                } else {
                    Card current={0,7};
                    if(k>0) current=trick[best];
                    index=computerMove(p[who],lead,trump,current,k>0 && ((leader+best)%4)%2==who%2);
                }
                trick[k]=p[who].hand[index];
				
                for(int j=index;j<p[who].cardCount-1;j++) p[who].hand[j]=p[who].hand[j+1];
                p[who].cardCount--;
                if(who==2 && !savePartner(p[2])) {puts("Partner file error.");return;}
                if(k==0) lead=trick[k].suit;
                else if(beats(trick[k],trick[best],lead,trump)) best=k;
                sprintf(msg,"Player %d played: %s %s",who+1,ranks[trick[k].rank-7],suits[trick[k].suit]);report(msg);
            }
            leader=(leader+determineTrickWinner(trick,lead,trump))%4;
            if(leader%2==0) tricks++;
            sprintf(msg,"Winner: Player %d | Tricks: Team 1 %d, Team 2 %d",leader+1,tricks,t+1-tricks);report(msg);
        }
        updateScore(tricks,selector,&s1,&s2,&draw);
        sprintf(msg,"Deal result: %d-%d | Match score: %d-%d%s",tricks,8-tricks,s1,s2,draw?" (draw)":"");report(msg);
        selector=(selector+1)%4;
    }
    sprintf(msg,"Team %d wins the match!",s1>=10?1:2);report(msg);
}


int main(void) {
    srand((unsigned)time(NULL));
    while(1) {
        puts("\n===== OMI GAME =====\n1. Start game\n2. Rules\n3. Exit");printf("Enter choice: ");
        int choice=readChoice();
        if(choice==1) match();
        else if(choice==2) puts("Follow the leading suit if possible. Highest trump wins, otherwise highest leading suit wins. First team to reach 10 points wins.");
        else if(choice==3) return 0;
        else puts("Invalid choice.");
    }
}
