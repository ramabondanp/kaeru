//
// SPDX-FileCopyrightText: 2026 Rama Bondan Prakoso <ramanarubp@gmail.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//

#include <board_ops.h>

// Scan code mtk_detect_key() uses for VOLUME DOWN on this device. Confirmed on
// the real hardware: volume down is not on the keypad matrix (KP_MEM never
// changes) — it comes in through the PMIC path, where mtk_detect_key() reports
// it as code 17 (0x11). Volume up is the matrix key instead.
#define VOLUME_DOWN 17

void board_early_init(void) {
    printf("Entering early init for Infinix HOT 20 5G (X666)\n");
}

void board_late_init(void) {
    printf("Entering late init for Infinix HOT 20 5G (X666)\n");

    // Volume Down -> fastboot, so the user can enter the bootloader without a
    // host-side `adb reboot bootloader`. platform_init() has already brought up
    // the PMIC by this point, so mtk_detect_key() reads reliably here.
    if (mtk_detect_key(VOLUME_DOWN)) {
        set_bootmode(BOOTMODE_FASTBOOT);
        show_bootmode(BOOTMODE_FASTBOOT);
    }
}
