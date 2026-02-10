#include "process.h"
#include "console.h"
#include "utils.h"

static process_t processes[MAX_PROCESSES];
static int next_pid = 1;

void process_init(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
    }
    
    // Create initial processes
    create_process("init", 10);
    create_process("shell", 5);
    create_process("logger", 3);
}

int create_process(const char *name, int priority) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == -1) {
            processes[i].pid = next_pid++;
            strcpy(processes[i].name, name);
            processes[i].state = PROCESS_READY;
            processes[i].priority = priority;
            return processes[i].pid;
        }
    }
    return -1;
}

void kill_process(int pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            processes[i].state = PROCESS_TERMINATED;
            break;
        }
    }
}

void show_processes(void) {
    console_print("PID  NAME         STATE    PRIORITY\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid != -1 && processes[i].state != PROCESS_TERMINATED) {
            const char *state_str;
            switch (processes[i].state) {
                case PROCESS_RUNNING: state_str = "RUNNING"; break;
                case PROCESS_READY: state_str = "READY"; break;
                case PROCESS_WAITING: state_str = "WAITING"; break;
                default: state_str = "UNKNOWN";
            }
            console_print_int(processes[i].pid);
            console_print("    ");
            console_print(processes[i].name);
            
            // Add spacing for alignment
            int name_len = strlen(processes[i].name);
            int spaces = 12 - name_len;
            for (int j = 0; j < spaces; j++) {
                console_print(" ");
            }
            
            console_print(state_str);
            console_print("  ");
            console_print_int(processes[i].priority);
            console_print("\n");
        }
    }
}