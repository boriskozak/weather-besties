#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    char ssid[33];
    char pass[65];
    char place_query[64];  /* what was typed: "Upper Montclair, NJ" or "07043" */
    char place_name[64];   /* what the geocoder found */
    double lat, lon;
    bool has_coords;
    char names[48];        /* shown in the greeting; derived from kid1/kid2
                              on portal save, kept for the greeting only */
    char kid1[24];         /* first kid's name: My Day name tags */
    char kid2[24];         /* second kid's name: My Day name tags */
    bool celsius;
    bool night_off;        /* screen off at night (tap to wake) */
    bool auto_update;      /* install new firmware on its own, around 3 AM.
                              Default OFF here (Mike's fork defaults it on):
                              updates are normally push-then-tap in Settings. */
    bool uniform;          /* school uniform outfits in the rotation */
    uint8_t brightness;    /* screen brightness, 30..100 % (the picture is dimmed; the backlight is on/off) */
    uint16_t off_from, off_to;  /* night window: minutes after midnight, local time */
    uint8_t bike_bus;          /* 0 = Sunday ... 6 = Saturday, 7 = no bike bus */
    uint8_t cat;               /* 0 = black cat, 1 = pink cat, 2 = take turns */
    char cal_url[280];         /* kids calendar secret iCal link; "" = not set up.
                                  A secret: never log it, never show it on screen. */
} wb_settings_t;

void settings_defaults(wb_settings_t *s);
void settings_load(wb_settings_t *s);
void settings_save(const wb_settings_t *s);
