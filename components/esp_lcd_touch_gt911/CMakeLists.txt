set(REQ "esp_lcd")

# esp_lcd_touch is declared in idf_component.yml, which is only acted upon by the
# component manager. Add it explicitly when the component manager is disabled.
# It is listed unconditionally since the ESP-IDF 5.5.6 build below: with the
# manager enabled the requirement never reached this component and the build
# failed on esp_lcd_touch.h not found; naming it twice is harmless.
list(APPEND REQ esp_lcd_touch)

idf_component_register(SRCS "esp_lcd_touch_gt911.c" INCLUDE_DIRS "include" REQUIRES ${REQ})
