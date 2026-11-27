#ifndef FEEDAUDIT_H
#define FEEDAUDIT_H

#define FA_MAX_FEEDS 256
#define FA_NAME_LEN 128
#define FA_LABELS 4

/* Labels a person assigned after reading each author's title. */
extern const char *FA_LABEL_NAMES[FA_LABELS]; /* buyer, seller, agency, other */

typedef struct {
    char name[FA_NAME_LEN];
    long counts[FA_LABELS];
    long total;
} FaFeed;

typedef struct {
    FaFeed feeds[FA_MAX_FEEDS];
    int n;
} FaTable;

/* Add one row. Returns 0 on success, -1 for an unknown label, -2 when the table is full. */
int fa_add(FaTable *t, const char *feed, const char *label);

/* Read "feed,label" CSV (header row required). Returns rows read, or -(line number) on a bad row. */
long fa_read(FaTable *t, const char *path);

/* Buyer share of a feed as a fraction 0..1 (0 when the feed is empty). */
double fa_share(const FaFeed *f, int label);

/* Recall lost by narrowing a query: (broad - narrow) / broad. Returns -1 when broad <= 0 or narrow > broad. */
double fa_recall_lost(long broad, long narrow);

/* Share of the raw feed left after qualification: qualified / raw. Returns -1 on bad input. */
double fa_yield(long raw, long qualified);

#endif
