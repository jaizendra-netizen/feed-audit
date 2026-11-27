#include "../src/feedaudit.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static int checks = 0;
#define CHECK(c) do { checks++; if (!(c)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
#define NEAR(a, b) (fabs((a) - (b)) < 1e-9)

int main(void) {
    static FaTable t;
    CHECK(fa_add(&t, "feed-a", "buyer") == 0);
    CHECK(fa_add(&t, "feed-a", "seller") == 0);
    CHECK(fa_add(&t, "feed-a", "seller") == 0);
    CHECK(fa_add(&t, "feed-a", "agency") == 0);
    CHECK(fa_add(&t, "feed-b", "buyer") == 0);
    CHECK(fa_add(&t, "feed-a", "wizard") == -1);
    CHECK(t.n == 2);
    CHECK(t.feeds[0].total == 4);
    CHECK(NEAR(fa_share(&t.feeds[0], 0), 0.25));
    CHECK(NEAR(fa_share(&t.feeds[0], 1), 0.5));
    CHECK(NEAR(fa_share(&t.feeds[1], 0), 1.0));
    CHECK(NEAR(fa_share(&t.feeds[0], 99), 0.0));

    FaFeed empty; memset(&empty, 0, sizeof empty);
    CHECK(NEAR(fa_share(&empty, 0), 0.0));

    CHECK(NEAR(fa_recall_lost(100, 60), 0.4));
    CHECK(NEAR(fa_recall_lost(100, 100), 0.0));
    CHECK(fa_recall_lost(0, 0) < 0);
    CHECK(fa_recall_lost(10, 11) < 0);

    CHECK(NEAR(fa_yield(200, 5), 0.025));
    CHECK(fa_yield(0, 0) < 0);
    CHECK(fa_yield(5, 6) < 0);

    static FaTable r;
    CHECK(fa_read(&r, "examples/sample.csv") == 12);
    CHECK(r.n == 3);
    CHECK(fa_read(&r, "no-such-file.csv") == -1);

    printf("ok: %d checks\n", checks);
    return 0;
}
