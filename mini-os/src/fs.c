#include "fs.h"
#include "console.h"
#include "utils.h"

static file_t files[MAX_FILES];
static int file_count = 0;

void fs_init(void) {
    // Create some default files
    strcpy(files[0].name, "kernel.bin");
    files[0].size = 102400;
    files[0].type = 1;
    file_count++;
    
    strcpy(files[1].name, "config.txt");
    files[1].size = 512;
    files[1].type = 2;
    file_count++;
    
    strcpy(files[2].name, "log.txt");
    files[2].size = 2048;
    files[2].type = 2;
    file_count++;
    
    strcpy(files[3].name, "init");
    files[3].size = 8192;
    files[3].type = 3;
    file_count++;
}

void show_files(void) {
    console_print("File System:\n");
    console_print("NAME          SIZE    TYPE\n");
    for (int i = 0; i < file_count; i++) {
        console_print(files[i].name);
        // Add spacing for alignment
        int name_len = strlen(files[i].name);
        int spaces = 14 - name_len;
        for (int j = 0; j < spaces; j++) {
            console_print(" ");
        }
        console_print_int(files[i].size);
        console_print("    ");
        switch (files[i].type) {
            case 1: console_print("BINARY"); break;
            case 2: console_print("TEXT"); break;
            case 3: console_print("EXECUTABLE"); break;
            default: console_print("UNKNOWN"); break;
        }
        console_print("\n");
    }
}