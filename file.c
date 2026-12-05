#include "file.h"
#include <stdio.h>


int savePartner(Player player) {
    (void)player; return 0;
}



int loadPartner(Player *player) {
    (void)player; return 0;
}


int logMessage(const char *message) {
    FILE *fp=fopen("game_log.txt","a");
    if(fp==NULL) return 0;
    int ok=fprintf(fp,"%s\n",message)>=0;
    return fclose(fp)==0 && ok;
}
