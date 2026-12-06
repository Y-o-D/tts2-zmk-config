#define DT_DRV_COMPAT zmk_behavior_dpi_cycle

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <stdint.h>
#include <errno.h>
#include <zephyr/sys/util.h>

#include <paw3395.h>

LOG_MODULE_REGISTER(dpi_cycle, LOG_LEVEL_INF);

#if DT_NODE_EXISTS(DT_NODELABEL(pd0))

static const struct device *const dpi_sensor =
    DEVICE_DT_GET(DT_NODELABEL(pd0));

static const uint32_t cpi_steps[] = {
    1500, 2000, 2500, 3000
};

/* The overlay starts at 2500 CPI. */
static uint8_t current_step = 2;

static int on_dpi_cycle_pressed(
    struct zmk_behavior_binding *binding,
    struct zmk_behavior_binding_event event) {

    if (!device_is_ready(dpi_sensor)) {
        LOG_ERR("PAW3395 sensor is not ready");
        return -ENODEV;
    }

    uint8_t next_step =
        (current_step + 1) % ARRAY_SIZE(cpi_steps);

    struct sensor_value value = {
        .val1 = cpi_steps[next_step],
        .val2 = 0,
    };

    int err = sensor_attr_set(
        dpi_sensor,
        SENSOR_CHAN_ALL,
        PAW3395_ATTR_CPI,
        &value
    );

    if (err < 0) {
        LOG_ERR("Failed to set CPI: %d", err);
        return err;
    }

    current_step = next_step;
    LOG_INF("PAW3395 CPI set to %u", cpi_steps[current_step]);

    return 0;
}

#else

static int on_dpi_cycle_pressed(
    struct zmk_behavior_binding *binding,
    struct zmk_behavior_binding_event event) {
    LOG_ERR("PAW3395 node pd0 is not present in this build");
    return -ENODEV;
}

#endif

static int on_dpi_cycle_released(
    struct zmk_behavior_binding *binding,
    struct zmk_behavior_binding_event event) {
    return 0;
}

static const struct behavior_driver_api dpi_cycle_api = {
    .binding_pressed = on_dpi_cycle_pressed,
    .binding_released = on_dpi_cycle_released,
};

#define DPI_CYCLE_INST(n) \
    BEHAVIOR_DT_INST_DEFINE( \
        n, NULL, NULL, NULL, NULL, POST_KERNEL, \
        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, \
        &dpi_cycle_api);

DT_INST_FOREACH_STATUS_OKAY(DPI_CYCLE_INST)
