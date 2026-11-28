#include "save.h"

#include "gamevar.h"

void saveRead(GameVar* gameVar) {
    char buf[32];
    int valid;
    for (int i = 0; i < 5; i++) {
        snprintf(buf, sizeof(buf), "world%d.dat", i + 1);
        FILE *fp = fopen(buf, "r");
        if (!fp) {
            fp = fopen(buf, "w");
            fprintf(fp, "0");
            fclose(fp);
        }
        fscanf(fp, "%d", &valid);
        if (valid == 1) gameVar->savedWorld[i].valid = 1;
        else gameVar->savedWorld[i].valid = 0;
        fclose(fp);
    }

    for (int i = 0; i < 5; i++) {
        snprintf(buf, sizeof(buf), "character%d.dat", i + 1);
        FILE *fp = fopen(buf, "r");
        if (!fp) {
            fp = fopen(buf, "w");
            fprintf(fp, "0");
            fclose(fp);
        }
        fscanf(fp, "%d", &valid);
        if (valid == 1) gameVar->savedCharacter[i].valid = 1;
        else gameVar->savedCharacter[i].valid = 0;
        fclose(fp);
    }
}

void saveWrite(GameVar* gameVar) {
    char buf[32];
    int valid;
    for (int i = 0; i < 5; i++) {
        snprintf(buf, sizeof(buf), "world%d.dat", i + 1);
        FILE *fp = fopen(buf, "w");
        fprintf(fp, "%d", gameVar->savedWorld[i].valid);
        fclose(fp);
    }

    for (int i = 0; i < 5; i++) {
        snprintf(buf, sizeof(buf), "character%d.dat", i + 1);
        FILE *fp = fopen(buf, "w");
        fprintf(fp, "%d", gameVar->savedCharacter[i].valid);
        fclose(fp);
    }
}
