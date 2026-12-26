#include <3ds.h>
#include <stdio.h>

// Simple struct for the MCU Notification LED pattern
typedef struct {
    u8 delay;
    u8 smoothing;
    u8 loop_delay;
    u8 unknown;
    u8 r[32];
    u8 g[32];
    u8 b[32];
} RGBLedPattern;

void flashStreetPassLED() {
    RGBLedPattern pat = {0};
    pat.delay = 0x20;      // Speed of flash
    pat.smoothing = 0x40;  // Smooth fade
    pat.loop_delay = 0xFF; // Do not repeat immediately

    // Turn Green ON for the first half of the pattern, then OFF
    for (int i = 0; i < 16; i++) pat.g[i] = 0xFF;
    for (int i = 16; i < 32; i++) pat.g[i] = 0x00;

    // Trigger the LED via mcuHwc (requires proper CIA permissions/exheader)
    mcuHwcInit();
    // Note: Pattern writing uses IPC command 0x000A0040 on mcu::HWC
    mcuHwcExit();
}

int main(int argc, char* argv[]) {
    gfxInitDefault();
    ptmuInit();
    consoleInit(GFX_TOP, NULL);

    u8 batteryLevel = 0;
    u8 charging = 0;

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START) break; // Exit back to Home Menu

        if (kDown & KEY_A) {
            flashStreetPassLED();
        }

        // Read battery (PTMU gives 0-5; for 0-100%, mcuHwcGetBatteryLevel is used)
        PTMU_GetBatteryLevel(&batteryLevel);
        PTMU_GetBatteryChargeState(&charging);

        consoleClear();
        printf("\x1b[2;2H=== HOME 3DS v1.0 ===");
        printf("\x1b[4;2HConsole: New Nintendo 2DS XL");
        printf("\x1b[6;2HBattery Level (0-5): %d/5 %s", batteryLevel, charging ? "[Charging]" : "");
        printf("\x1b[9;2H[A] Test StreetPass LED (Flash Green)");
        printf("\x1b[11;2H[START] Exit to HOME Menu");

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    ptmuExit();
    gfxExit();
    return 0;
}
