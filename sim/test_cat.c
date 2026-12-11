/* Tests for components/wb_ui/cat.c (seasonal hats, props, Hanukkah candles).
 * Run: make test (in sim/). Dates: Hanukkah 2026 first candle Fri Dec 4. */
#include <stdio.h>

#include "cat.h"

static int fails;
#define CHECK(cond, msg)                                   \
    do {                                                   \
        if (!(cond)) {                                     \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, msg); \
            fails++;                                       \
        }                                                  \
    } while (0)

int main(void)
{
    /* Hanukkah 2026: Dec 4 is the first evening. */
    CHECK(cat_hanukkah_candles(2026, 12, 3, 18) == -1, "day before Hanukkah");
    CHECK(cat_hanukkah_candles(2026, 12, 4, 12) == 0, "first day before sundown");
    CHECK(cat_hanukkah_candles(2026, 12, 4, 18) == 1, "first evening");
    CHECK(cat_hanukkah_candles(2026, 12, 11, 18) == 8, "eighth evening");
    CHECK(cat_hanukkah_candles(2026, 12, 12, 12) == 8, "morning after the eighth night");
    CHECK(cat_hanukkah_candles(2026, 12, 12, 18) == -1, "Hanukkah over");
    CHECK(cat_hanukkah_candles(2040, 12, 10, 18) == -1, "outside the table");

    cat_season_t s;
    cat_season(2026, 10, 15, 12, &s);
    CHECK(s.prop == CAT_SEASON_PROP_PUMPKIN && s.hat == CAT_SEASON_HAT_NONE, "October pumpkin, no hat");
    cat_season(2026, 10, 31, 12, &s);
    CHECK(s.hat == CAT_SEASON_HAT_WITCH && s.prop == CAT_SEASON_PROP_PUMPKIN, "Halloween witch hat");
    cat_season(2026, 12, 20, 12, &s);
    CHECK(s.hat == CAT_SEASON_HAT_SANTA && s.prop == CAT_SEASON_PROP_PRESENT, "Christmas week");
    cat_season(2026, 12, 11, 18, &s);
    CHECK(s.prop == CAT_SEASON_PROP_MENORAH && s.candles == 8, "menorah wins the prop slot");
    cat_season(2026, 6, 15, 12, &s);
    CHECK(s.hat == CAT_SEASON_HAT_NONE && s.prop == CAT_SEASON_PROP_NONE && s.candles == -1, "plain summer day");
    CHECK(s.doy == 166, "day of year, Jun 15 2026");
    cat_season(2028, 12, 31, 12, &s);
    CHECK(s.doy == 366, "leap year Dec 31");

    printf(fails ? "%d FAILED\n" : "all cat tests passed\n", fails);
    return fails != 0;
}
