#include "device.h"
#include "console.h"
#include "utils.h"

static device_t devices[MAX_DEVICES];
static int device_count = 0;

void device_init(void) {
    register_device("Console (tty0)", DEVICE_CONSOLE, DEVICE_READY);
    register_device("System Timer", DEVICE_TIMER, DEVICE_READY);
    register_device("Keyboard", DEVICE_KEYBOARD, DEVICE_READY);
    register_device("Virtual Disk", DEVICE_DISK, DEVICE_READY);
}

void register_device(const char *name, int type, int status) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].type = type;
        devices[device_count].status = status;
        device_count++;
    }
}

void show_devices(void) {
    console_print("Connected Devices:\n");
    for (int i = 0; i < device_count; i++) {
        console_print("- ");
        console_print(devices[i].name);
        console_print(": ");
        console_print(devices[i].status == DEVICE_READY ? "READY" : "NOT READY");
        console_print("\n");
    }
}