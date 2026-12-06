#define DT_DRV_COMPAT zmk_input_processor_drop_xy

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>
#include <zephyr/input/input.h>

#include <drivers/input_processor.h>
#include <zmk/keymap.h>

static int drop_xy_handle_event(
    const struct device *dev,
    struct input_event *event,
    uint32_t param1,
    uint32_t param2,
    struct zmk_input_processor_state *state
) {
    bool cursor_enabled =
        zmk_keymap_layer_active(1) &&
        !zmk_keymap_layer_active(2) &&
        !zmk_keymap_layer_active(3);

    if (!cursor_enabled &&
        event->type == INPUT_EV_REL &&
        (event->code == INPUT_REL_X ||
         event->code == INPUT_REL_Y)) {
        return ZMK_INPUT_PROC_STOP;
    }

    return ZMK_INPUT_PROC_CONTINUE;
}

static const struct zmk_input_processor_driver_api drop_xy_api = {
    .handle_event = drop_xy_handle_event,
};

#define DROP_XY_INST(n)                                      \
    DEVICE_DT_INST_DEFINE(                                   \
        n, NULL, NULL, NULL, NULL, POST_KERNEL,              \
        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &drop_xy_api);

DT_INST_FOREACH_STATUS_OKAY(DROP_XY_INST)
