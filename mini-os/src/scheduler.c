#include "scheduler.h"
#include "console.h"

static int time_slice = 10; // ms
static int scheduler_ticks = 0;
static int context_switches = 0;

void scheduler_init(void) {
    time_slice = 10;
    scheduler_ticks = 0;
    context_switches = 0;
}

void show_scheduler_info(void) {
    console_print("Scheduler Information:\n");
    console_print("Algorithm:      Round Robin\n");
    console_print("Time Slice:     ");
    console_print_int(time_slice);
    console_print(" ms\n");
    console_print("Scheduler Ticks:");
    console_print_int(scheduler_ticks);
    console_print("\n");
    console_print("Context Switches: ");
    console_print_int(context_switches);
    console_print("\n");
    console_print("Ready Queue:    3 processes\n");
    console_print("Running:        init (PID: 1)\n");
}