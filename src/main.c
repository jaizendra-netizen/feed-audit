#include "feedaudit.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long to_long(const char *s, const char *what) {
    char *end;
    long v = strtol(s, &end, 10);
    if (*end || end == s) { fprintf(stderr, "error: %s must be a whole number\n", what); exit(2); }
    return v;
}

static void usage(void) {
    puts("feed-audit: who is actually in a social feed?\n\n"
         "  feed-audit share FILE.csv [--min-buyer PCT]   buyer, seller, agency, other share per feed\n"
         "  feed-audit recall BROAD NARROW                recall lost by narrowing a query\n"
         "  feed-audit yield RAW QUALIFIED                share of the raw feed left after qualification\n\n"
         "FILE.csv has a header 'feed,label'; label is buyer, seller, agency or other,\n"
         "assigned by a person (or a title-grading step) for each post author or commenter.");
}

int main(int argc, char **argv) {
    if (argc < 2) { usage(); return 2; }
    if (strcmp(argv[1], "share") == 0 && argc >= 3) {
        double min_buyer = -1;
        if (argc == 5 && strcmp(argv[3], "--min-buyer") == 0) min_buyer = strtod(argv[4], NULL) / 100.0;
        else if (argc != 3) { usage(); return 2; }
        static FaTable t;
        long rows = fa_read(&t, argv[2]);
        if (rows < 0) { fprintf(stderr, "error: cannot read %s (bad header or bad row %ld)\n", argv[2], -rows); return 2; }
        int weak = 0;
        printf("%-32s %6s %7s %7s %7s %7s\n", "feed", "n", "buyer", "seller", "agency", "other");
        for (int i = 0; i < t.n; i++) {
            FaFeed *f = &t.feeds[i];
            printf("%-32s %6ld %6.1f%% %6.1f%% %6.1f%% %6.1f%%", f->name, f->total,
                   100 * fa_share(f, 0), 100 * fa_share(f, 1), 100 * fa_share(f, 2), 100 * fa_share(f, 3));
            if (min_buyer >= 0 && fa_share(f, 0) < min_buyer) { printf("  <- below minimum"); weak++; }
            putchar('\n');
        }
        return weak ? 1 : 0;
    }
    if (strcmp(argv[1], "recall") == 0 && argc == 4) {
        double r = fa_recall_lost(to_long(argv[2], "BROAD"), to_long(argv[3], "NARROW"));
        if (r < 0) { fprintf(stderr, "error: need BROAD > 0 and 0 <= NARROW <= BROAD\n"); return 2; }
        printf("%.1f%% of recall lost\n", 100 * r);
        return 0;
    }
    if (strcmp(argv[1], "yield") == 0 && argc == 4) {
        double y = fa_yield(to_long(argv[2], "RAW"), to_long(argv[3], "QUALIFIED"));
        if (y < 0) { fprintf(stderr, "error: need RAW > 0 and 0 <= QUALIFIED <= RAW\n"); return 2; }
        printf("%.1f%% of the raw feed qualified\n", 100 * y);
        return 0;
    }
    usage();
    return 2;
}
