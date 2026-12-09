/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/hid_indicators_changed.h>
#include "hid_indicators.h"
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#define LED_NLCK 0x01
#define LED_CLCK 0x02
struct hid_indicators_state { uint8_t indicators; };
static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);
static lv_obj_t *caps;
static lv_obj_t *num;

static void set_lock(lv_obj_t *obj, bool active) {
    lv_obj_set_style_bg_opa(obj, active ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(obj, lv_color_white(), 0);
    lv_obj_set_style_text_color(obj, active ? lv_color_black() : lv_color_white(), 0);
}
static void hid_indicators_update_cb(struct hid_indicators_state state) {
    struct zmk_widget_hid_indicators *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        set_lock(caps, (state.indicators & LED_CLCK) != 0);
        set_lock(num, (state.indicators & LED_NLCK) != 0);
    }
}
static struct hid_indicators_state hid_indicators_get_state(const zmk_event_t *eh) {
    const struct zmk_hid_indicators_changed *ev = as_zmk_hid_indicators_changed(eh);
    return (struct hid_indicators_state){ .indicators = ev->indicators };
}
ZMK_DISPLAY_WIDGET_LISTENER(widget_hid_indicators, struct hid_indicators_state,
                            hid_indicators_update_cb, hid_indicators_get_state)
ZMK_SUBSCRIPTION(widget_hid_indicators, zmk_hid_indicators_changed);

int zmk_widget_hid_indicators_init(struct zmk_widget_hid_indicators *widget, lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 66, 13);
    lv_obj_set_style_bg_opa(widget->obj, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(widget->obj, 0, 0);
    lv_obj_set_style_pad_all(widget->obj, 0, 0);
    caps = lv_label_create(widget->obj);
    num = lv_label_create(widget->obj);
    lv_label_set_text(caps, "CAPS");
    lv_label_set_text(num, "NUM");
    lv_obj_set_style_pad_hor(caps, 1, 0);
    lv_obj_set_style_pad_hor(num, 1, 0);
    lv_obj_align(caps, LV_ALIGN_TOP_LEFT, 0, 1);
    lv_obj_align(num, LV_ALIGN_TOP_RIGHT, 0, 1);
    set_lock(caps, false);
    set_lock(num, false);
    sys_slist_append(&widgets, &widget->node);
    widget_hid_indicators_init();
    return 0;
}
lv_obj_t *zmk_widget_hid_indicators_obj(struct zmk_widget_hid_indicators *widget) {
    return widget->obj;
}
