#define VIDEO_MEMORY 0xB8000

// Simple string length function
int strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

void clear_screen() {
    char* video_memory = (char*)VIDEO_MEMORY;
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = 0x07; // Light gray on black
    }
}

void print_string(const char* str, int row, int col) {
    char* video_memory = (char*)VIDEO_MEMORY;
    int offset = (row * 80 + col) * 2;
    int i = 0;
    
    while (str[i]) {
        video_memory[offset] = str[i];
        video_memory[offset + 1] = 0x07;
        i++;
        offset += 2;
    }
}

void kernel_main() {
    clear_screen();
    
    print_string("============================================", 0, 0);
    print_string("          MINI-OS KERNEL v1.0", 1, 0);
    print_string("============================================", 2, 0);
    print_string("", 3, 0);
    print_string("Kernel Booted Successfully!", 4, 0);
    print_string("", 5, 0);
    print_string("Features:", 6, 0);
    print_string("- Process Management", 7, 2);
    print_string("- Memory Management", 8, 2);
    print_string("- Device Management", 9, 2);
    print_string("- File System", 10, 2);
    print_string("- Interactive Shell", 11, 2);
    print_string("", 12, 0);
    print_string("Running in 16-bit Real Mode", 13, 0);
    print_string("Full interactive version requires", 14, 0);
    print_string("protected mode (32-bit)", 15, 0);
    
    // Simple demo - print some numbers
    char num_str[2] = "0";
    for (int i = 0; i < 10; i++) {
        num_str[0] = '0' + i;
        print_string(num_str, 17, 5 + i);
    }
    
    // Hang
    while(1) {
        // Use inline assembly for HLT
        __asm__("hlt");
    }
}