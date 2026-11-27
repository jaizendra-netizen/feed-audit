#include "feedaudit.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *FA_LABEL_NAMES[FA_LABELS] = {"buyer", "seller", "agency", "other"};

static int label_index(const char *s) {
    for (int i = 0; i < FA_LABELS; i++)
        if (strcmp(s, FA_LABEL_NAMES[i]) == 0) return i;
    return -1;
}

int fa_add(FaTable *t, const char *feed, const char *label) {
    int li = label_index(label);
    if (li < 0) return -1;
    int idx = -1;
    for (int i = 0; i < t->n; i++)
        if (strcmp(t->feeds[i].name, feed) == 0) { idx = i; break; }
    if (idx < 0) {
        if (t->n >= FA_MAX_FEEDS) return -2;
        idx = t->n++;
        memset(&t->feeds[idx], 0, sizeof(FaFeed));
        strncpy(t->feeds[idx].name, feed, FA_NAME_LEN - 1);
    }
    t->feeds[idx].counts[li]++;
    t->feeds[idx].total++;
    return 0;
}

static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = 0;
}

long fa_read(FaTable *t, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    char line[512];
    long lineno = 0, rows = 0;
    while (fgets(line, sizeof line, f)) {
        lineno++;
        trim(line);
        if (lineno == 1) {
            if (strcmp(line, "feed,label") != 0) { fclose(f); return -1; }
            continue;
        }
        if (!line[0]) continue;
        char *comma = strrchr(line, ',');
        if (!comma) { fclose(f); return -lineno; }
        *comma = 0;
        if (fa_add(t, line, comma + 1) != 0) { fclose(f); return -lineno; }
        rows++;
    }
    fclose(f);
    return rows;
}

double fa_share(const FaFeed *f, int label) {
    if (!f || f->total == 0 || label < 0 || label >= FA_LABELS) return 0.0;
    return (double)f->counts[label] / (double)f->total;
}

double fa_recall_lost(long broad, long narrow) {
    if (broad <= 0 || narrow < 0 || narrow > broad) return -1.0;
    return (double)(broad - narrow) / (double)broad;
}

double fa_yield(long raw, long qualified) {
    if (raw <= 0 || qualified < 0 || qualified > raw) return -1.0;
    return (double)qualified / (double)raw;
}
