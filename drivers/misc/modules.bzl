load(":drivers/misc/isl97900_led/modules.bzl", register_isl97900_led = "register_modules")
load(":drivers/misc/lkdtm/modules.bzl", register_lkdtm = "register_modules")

def register_modules(registry):
    register_lkdtm(registry)
    register_isl97900_led(registry)

    registry.register(
        name = "drivers/misc/qseecom_proxy",
        out = "qseecom_proxy.ko",
        config = "CONFIG_QSEECOM_PROXY",
        srcs = [
            # do not sort
            "drivers/misc/qseecom_proxy.c",
        ],
    )

    registry.register(
        name = "drivers/misc/bootmarker_proxy",
        out = "bootmarker_proxy.ko",
        config = "CONFIG_BOOTMARKER_PROXY",
        srcs = [
            # do not sort
            "drivers/misc/bootmarker_proxy.c",
        ],
    )

    registry.register(
        name = "drivers/misc/frpc-adsprpc",
        out = "frpc-adsprpc.ko",
        config = "CONFIG_QTI_FASTRPC",
        srcs = [
            # do not sort
            "drivers/misc/fastrpc.c",
        ],
        deps = [
            # do not sort
            "drivers/firmware/qcom/qcom-scm",
        ],
    )

    registry.register(
        name = "drivers/misc/tps6286",
        out = "tps6286.ko",
        config = "CONFIG_TPS6286_STEP_DOWN_CONV",
        srcs = [
            # do not sort
            "drivers/misc/tps6286.c",
        ],
    )

    registry.register(
        name = "drivers/misc/ina234b",
        out = "ina234b.ko",
        config = "CONFIG_INA234_CURRENT_MONITOR",
        srcs = [
            # do not sort
            "drivers/misc/ina234b.c",
        ],
    )

    registry.register(
        name = "drivers/misc/slg4dc",
        out = "slg4dc.ko",
        config = "CONFIG_SLG4DC_SIGNAL_IC",
        srcs = [
            # do not sort
            "drivers/misc/slg4dc.c",
        ],
    )

    # ingres: Xiaomi hardware revision lookup (get_hw_version_platform etc.)
    registry.register(
        name = "drivers/misc/hwid/hwid",
        out = "hwid.ko",
        config = "CONFIG_MI_HARDWARE_ID",
        srcs = [
            # do not sort
            "drivers/misc/hwid/hwid.c",
            "drivers/misc/hwid/hwid.h",
        ],
    )

    # ingres bring-up: panic on reboot so the minidump keeps the log
    registry.register(
        name = "drivers/misc/neo_reboot_trap",
        out = "neo_reboot_trap.ko",
        config = "CONFIG_NEO_REBOOT_TRAP",
        srcs = [
            # do not sort
            "drivers/misc/neo_reboot_trap.c",
        ],
    )

    # ingres bring-up: report freed devices left on dpm_list (suspend panic)
    registry.register(
        name = "drivers/misc/neo_dpmdump",
        out = "neo_dpmdump.ko",
        config = "CONFIG_NEO_DPMDUMP",
        srcs = [
            # do not sort
            "drivers/misc/neo_dpmdump.c",
        ],
    )

    # ingres: WL2866D camera PMIC
    registry.register(
        name = "drivers/misc/wl2866d",
        out = "wl2866d.ko",
        config = "CONFIG_LDO_WL2866D",
        srcs = [
            # do not sort
            "drivers/misc/wl2866d.c",
        ],
    )
