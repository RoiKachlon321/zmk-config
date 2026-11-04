/* Logs why the controller restarted, so a USB log shows crash vs sleep wake vs reset. */
#include <zephyr/drivers/hwinfo.h>
#include <zephyr/init.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

LOG_MODULE_REGISTER(boot_log, LOG_LEVEL_INF);

struct reset_name {
    uint32_t bit;
    const char *name;
};

static const struct reset_name reset_names[] = {
    {RESET_PIN, "reset pin"},
    {RESET_SOFTWARE, "software (flash/bootloader/sys_reset)"},
    {RESET_BROWNOUT, "brownout (low battery)"},
    {RESET_POR, "power on"},
    {RESET_WATCHDOG, "watchdog (hang)"},
    {RESET_DEBUG, "debugger"},
    {RESET_LOW_POWER_WAKE, "wake from deep sleep"},
    {RESET_CPU_LOCKUP, "CPU lockup (crash)"},
    {RESET_HARDWARE, "hardware"},
};

/* boot_log_init - reads and clears the reset cause, logs each set bit by name */
static int boot_log_init(void) {
    uint32_t cause = 0;

    if (hwinfo_get_reset_cause(&cause) != 0) {
        LOG_WRN("Boot: reset cause unavailable");
        return 0;
    }
    hwinfo_clear_reset_cause();

    LOG_INF("Boot: reset cause 0x%08x", cause);
    for (size_t i = 0; i < ARRAY_SIZE(reset_names); i++) {
        if (cause & reset_names[i].bit) {
            LOG_INF("Boot: %s", reset_names[i].name);
        }
    }
    return 0;
}

SYS_INIT(boot_log_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
