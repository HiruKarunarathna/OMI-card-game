#include "file.h"
#include <stdio.h>



int savePartner(Player p) {
    FILE *f = fopen("partner.txt", "w");
	
    if (!f) return 0;
    int ok = 1;
	
    for (int i=0; i<p.cardCount; i++)
        if (fprintf(f,"%d %d\n",p.hand[i].suit,p.hand[i].rank)<0) ok=0;
    return fclose(f)==0 && ok;
}


int loadPartner(Player *p) {
    FILE *f=fopen("partner.txt","r");
	
    if (!f) return 0;
    int s,r,n=0,result,ok=1;
	
    while ((result=fscanf(f,"%d %d",&s,&r))==2) {
        if(n>=8 || s<0 || s>3 || r<7 || r>14) {ok=0;break;}
        p->hand[n++]=(Card){s,r};
    }
	
    if(result!=EOF) ok=0;
    p->cardCount=n;
    return fclose(f)==0 && ok;
	
}

int logMessage(const char *message) {
    FILE *f=fopen("game_log.txt","a");
	
    if(!f) return 0;
    int ok=fprintf(f,"%s\n",message)>=0;
    return fclose(f)==0 && ok;
}