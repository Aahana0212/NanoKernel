#include "memory.h"
#include "console.h"
#include "utils.h"

#define MEMORY_SIZE 1024 * 1024 * 1024 // 1GB
#define PAGE_SIZE 4096

static uint8_t memory_pool[MEMORY_SIZE];
static uint32_t memory_used = 0;
static uint32_t kernel_memory = 0;
static uint32_t process_memory = 0;

void memory_init(void) {
    kernel_memory = sizeof(memory_pool) / 4; // Reserve 25% for kernel
    memory_used = kernel_memory;
    memset(memory_pool, 0, MEMORY_SIZE);
}

void* kmalloc(uint32_t size) {
    if (memory_used + size > MEMORY_SIZE) {
        return NULL;
    }
    void *ptr = &memory_pool[memory_used];
    memory_used += size;
    return ptr;
}

void show_memory_status(void) {
    uint32_t total_mb = MEMORY_SIZE / (1024 * 1024);
    uint32_t used_mb = memory_used / (1024 * 1024);
    uint32_t free_mb = total_mb - used_mb;
    uint32_t kernel_mb = kernel_memory / (1024 * 1024);
    uint32_t process_mb = process_memory / (1024 * 1024);
    
    console_print("Memory Usage:\n");
    console_print("Total:    ");
    console_print_int(total_mb);
    console_print(" MB\n");
    console_print("Used:     ");
    console_print_int(used_mb);
    console_print(" MB\n");
    console_print("Free:     ");
    console_print_int(free_mb);
    console_print(" MB\n");
    console_print("Kernel:   ");
    console_print_int(kernel_mb);
    console_print(" MB\n");
    console_print("Process:  ");
    console_print_int(process_mb);
    console_print(" MB\n");
}