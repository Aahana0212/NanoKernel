#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

void memory_init(void);
void* kmalloc(uint32_t size);
void show_memory_status(void);

#endif