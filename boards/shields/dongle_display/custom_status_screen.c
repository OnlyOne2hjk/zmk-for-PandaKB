/* SPDX-License-Identifier: MIT */
#include "custom_status_screen.h"
#include "widgets/battery_status.h"
#include "widgets/layer_status.h"
#include "widgets/output_status.h"
#include "widgets/hid_indicators.h"
#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static struct zmk_widget_dongle_battery_status battery_widget;
static struct zmk_widget_layer_status layer_widget;
static struct zmk_widget_output_status output_widget;
static struct zmk_widget_hid_indicators locks_widget;
static lv_style_t text_style;

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(screen, 0, 0);
    lv_obj_set_style_pad_all(screen, 0, 0);
    lv_style_init(&text_style);
    lv_style_set_text_font(&text_style, &lv_font_unscii_8);
    lv_style_set_text_color(&text_style, lv_color_white());
    lv_style_set_text_letter_space(&text_style, 0);
    lv_obj_add_style(screen, &text_style, LV_PART_MAIN);

    zmk_widget_dongle_battery_status_init(&battery_widget, screen);
    lv_obj_align(zmk_widget_dongle_battery_status_obj(&battery_widget), LV_ALIGN_TOP_LEFT, 2, 1);
    zmk_widget_output_status_init(&output_widget, screen);
    lv_obj_align(zmk_widget_output_status_obj(&output_widget), LV_ALIGN_TOP_RIGHT, -2, 1);

    lv_obj_t *rule = lv_obj_create(screen);
    lv_obj_set_size(rule, 124, 1);
    lv_obj_set_style_bg_color(rule, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(rule, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(rule, 0, 0);
    lv_obj_set_style_pad_all(rule, 0, 0);
    lv_obj_align(rule, LV_ALIGN_TOP_MID, 0, 15);

    zmk_widget_layer_status_init(&layer_widget, screen);
    lv_obj_align(zmk_widget_layer_status_obj(&layer_widget), LV_ALIGN_TOP_LEFT, 2, 20);
    zmk_widget_hid_indicators_init(&locks_widget, screen);
    lv_obj_align(zmk_widget_hid_indicators_obj(&locks_widget), LV_ALIGN_TOP_RIGHT, -2, 18);
    return screen;
}
