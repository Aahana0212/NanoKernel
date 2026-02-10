#include "ipc.h"
#include "console.h"
#include "utils.h"

static ipc_channel_t ipc_channels[MAX_IPC_CHANNELS];
static int channel_count = 0;

void ipc_init(void) {
    // Create some default IPC channels
    strcpy(ipc_channels[0].name, "shm_console");
    ipc_channels[0].message_count = 0;
    ipc_channels[0].process_count = 2;
    channel_count++;
    
    strcpy(ipc_channels[1].name, "msg_system");
    ipc_channels[1].message_count = 4;
    ipc_channels[1].process_count = 3;
    channel_count++;
    
    strcpy(ipc_channels[2].name, "pipe_log");
    ipc_channels[2].message_count = 8;
    ipc_channels[2].process_count = 2;
    channel_count++;
}

void show_ipc_status(void) {
    console_print("IPC Channels:\n");
    for (int i = 0; i < channel_count; i++) {
        console_print("- ");
        console_print(ipc_channels[i].name);
        console_print(": ");
        console_print_int(ipc_channels[i].process_count);
        console_print(" processes, ");
        console_print_int(ipc_channels[i].message_count);
        console_print(" messages queued\n");
    }
}