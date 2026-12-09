/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zmk/battery.h>
#include <zmk/display.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/event_manager.h>
#include "battery_status.h"
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);
struct battery_state { uint8_t source; uint8_t level; };
static lv_obj_t *levels[2];

static void update(struct battery_state state) {
    if (state.source >= 2 || levels[state.source] == NULL) return;
    lv_label_set_text_fmt(levels[state.source], "%c %u%%",
                          state.source == 0 ? 'L' : 'R', state.level);
}
static void battery_status_update_cb(struct battery_state state) {
    struct zmk_widget_dongle_battery_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { update(state); }
}
static struct battery_state battery_status_get_state(const zmk_event_t *eh) {
    const struct zmk_peripheral_battery_state_changed *ev =
        as_zmk_peripheral_battery_state_changed(eh);
    if (ev == NULL) return (struct battery_state){ .source = 255 };
    return (struct battery_state){ .source = ev->source, .level = ev->state_of_charge };
}
ZMK_DISPLAY_WIDGET_LISTENER(widget_dongle_battery_status, struct battery_state,
                            battery_status_update_cb, battery_status_get_state)
ZMK_SUBSCRIPTION(widget_dongle_battery_status, zmk_peripheral_battery_state_changed);

int zmk_widget_dongle_battery_status_init(struct zmk_widget_dongle_battery_status *widget,
                                          lv_obj_t *parent) {
    widget->obj = lv_obj_create(parent);
    lv_obj_set_size(widget->obj, 98, 11);
    lv_obj_set_style_bg_opa(widget->obj, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(widget->obj, 0, 0);
    lv_obj_set_style_pad_all(widget->obj, 0, 0);
    for (int i = 0; i < 2; i++) {
        levels[i] = lv_label_create(widget->obj);
        lv_label_set_text(levels[i], i == 0 ? "L --" : "R --");
        lv_obj_align(levels[i], LV_ALIGN_TOP_LEFT, i == 0 ? 0 : 49, 0);
    }
    sys_slist_append(&widgets, &widget->node);
    widget_dongle_battery_status_init();
    return 0;
}
lv_obj_t *zmk_widget_dongle_battery_status_obj(struct zmk_widget_dongle_battery_status *widget) {
    return widget->obj;
}
