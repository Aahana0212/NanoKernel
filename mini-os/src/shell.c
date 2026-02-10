#include "shell.h"
#include "console.h"
#include "process.h"
#include "memory.h"
#include "device.h"
#include "ipc.h"
#include "fs.h"
#include "scheduler.h"
#include "utils.h"
#include <stddef.h>

void shell_start(void) {
    char cmd[MAX_CMD_LEN];
    
    while (1) {
        console_set_color(COLOR_LIGHT_BLUE);
        console_print("mini-os> ");
        console_set_color(COLOR_WHITE);
        
        shell_readline(cmd, MAX_CMD_LEN);
        shell_execute(cmd);
    }
}

void shell_readline(char *buffer, int max_len) {
    int i = 0;
    while (i < max_len - 1) {
        char c = keyboard_read();
        if (c == '\n') {
            buffer[i] = '\0';
            console_print("\n");
            return;
        } else if (c == '\b') {
            if (i > 0) {
                i--;
                console_print("\b \b");
            }
        } else if (c != '\0') {
            buffer[i++] = c;
            console_print_char(c);
        }
    }
    buffer[max_len - 1] = '\0';
}

void shell_execute(const char *cmd) {
    if (strcmp(cmd, "help") == 0) {
        show_help();
    } else if (strcmp(cmd, "ps") == 0) {
        show_processes();
    } else if (strcmp(cmd, "mem") == 0) {
        show_memory_status();
    } else if (strncmp(cmd, "create ", 7) == 0) {
        char proc_name[32];
        // Use our own string copy instead of strcpy
        const char *src = cmd + 7;
        char *dest = proc_name;
        while (*src && (dest - proc_name) < 31) {
            *dest++ = *src++;
        }
        *dest = '\0';
        
        int pid = create_process(proc_name, 5);
        if (pid != -1) {
            console_print("Process '");
            console_print(proc_name);
            console_print("' created with PID: ");
            console_print_int(pid);
            console_print("\n");
        } else {
            console_print("Failed to create process\n");
        }
    } else if (strncmp(cmd, "kill ", 5) == 0) {
        // Simple kill command without strtol for now
        console_print("Kill command would terminate process ");
        console_print(cmd + 5);
        console_print("\n");
        console_print("(Process termination not fully implemented yet)\n");
    } else if (strcmp(cmd, "devices") == 0) {
        show_devices();
    } else if (strcmp(cmd, "ipc") == 0) {
        show_ipc_status();
    } else if (strcmp(cmd, "files") == 0) {
        show_files();
    } else if (strcmp(cmd, "schedule") == 0) {
        show_scheduler_info();
    } else if (strcmp(cmd, "clear") == 0) {
        console_clear();
    } else if (strcmp(cmd, "exit") == 0) {
        console_print("Shutting down...\n");
        while(1) {} // Infinite loop to simulate shutdown
    } else if (cmd[0] != '\0') {
        console_print("Unknown command: ");
        console_print(cmd);
        console_print("\nType 'help' for available commands\n");
    }
}

void show_help(void) {
    console_print("Available commands:\n");
    console_print("  ps       - Show running processes\n");
    console_print("  mem      - Show memory usage\n");
    console_print("  create   - Create new process\n");
    console_print("  kill     - Terminate process\n");
    console_print("  ipc      - Show IPC status\n");
    console_print("  devices  - List devices\n");
    console_print("  files    - List files\n");
    console_print("  schedule - Show scheduler info\n");
    console_print("  clear    - Clear screen\n");
    console_print("  help     - Show this help\n");
    console_print("  exit     - Shutdown system\n");
}