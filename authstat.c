// authstat.c  -  gcc authstat.c -o authstat
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_IPS 4096


struct entry { char ip[64]; int count; };
static struct entry tab[MAX_IPS];
static int n;

// The add function
///////////* 

static void add(const char *ip) {
    for (int i = 0; i < n; i++)
        if (strcmp(tab[i].ip, ip) == 0) { tab[i].count++; return; }
    if (n < MAX_IPS) {
        snprintf(tab[n].ip, sizeof tab[n].ip, "%s", ip);
        tab[n++].count = 1;
    }
}
/*
   the for loop walks through every used row. strcmp return 0
   when two strings are identical. */

static int cmp(const void *a, const void *b) {
    return ((const struct entry *)b)->count - ((const struct entry *)a)->count;
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "/var/log/auth.log";
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); return 1; }

    char line[2048];
    while (fgets(line, sizeof line, f)) {
        if (!strstr(line, "Failed password")) continue;
        char *from = strstr(line, " from ");
        if (!from) continue;
        char ip[64];
        if (sscanf(from + 6, "%63s", ip) == 1) add(ip);
    }
    fclose(f);

    qsort(tab, n, sizeof tab[0], cmp);
    for (int i = 0; i < n && i < 10; i++)
        printf("%6d  %s\n", tab[i].count, tab[i].ip);
    return 0;
}
