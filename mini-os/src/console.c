#include "console.h"
#include "utils.h"

static uint16_t* video_memory = (uint16_t*)0xB8000;
static int cursor_x = 0;
static int cursor_y = 0;
static uint8_t current_color = COLOR_LIGHT_GRAY;

void console_init(void) {
    console_clear();
}

void console_clear(void) {
    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            const int index = y * 80 + x;
            video_memory[index] = (current_color << 8) | ' ';
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void console_set_color(uint8_t color) {
    current_color = color;
}

void console_print_char(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        const int index = cursor_y * 80 + cursor_x;
        video_memory[index] = (current_color << 8) | c;
        cursor_x++;
        
        if (cursor_x >= 80) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    
    // Scroll if needed
    if (cursor_y >= 25) {
        // Simple scroll - move everything up one line
        for (int y = 1; y < 25; y++) {
            for (int x = 0; x < 80; x++) {
                video_memory[(y-1)*80 + x] = video_memory[y*80 + x];
            }
        }
        // Clear last line
        for (int x = 0; x < 80; x++) {
            video_memory[24*80 + x] = (current_color << 8) | ' ';
        }
        cursor_y = 24;
    }
}

void console_print(const char *str) {
    while (*str) {
        console_print_char(*str++);
    }
}

void console_print_int(int num) {
    if (num == 0) {
        console_print_char('0');
        return;
    }
    
    if (num < 0) {
        console_print_char('-');
        num = -num;
    }
    
    char buffer[32];
    int i = 0;
    
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }
    
    for (int j = i - 1; j >= 0; j--) {
        console_print_char(buffer[j]);
    }
}

// Simple keyboard input simulation
char keyboard_read(void) {
    // For now, simulate keyboard input with predefined commands
    // In a real kernel, you'd read from keyboard port 0x60
    static const char *command_sequence[] = {
        "help",
        "ps", 
        "mem",
        "devices",
        "ipc", 
        "files",
        "schedule",
        "create test_proc",
        "clear",
        ""
    };
    static int current_command = 0;
    static int current_char = 0;
    
    const char *cmd = command_sequence[current_command];
    
    if (cmd[current_char] == '\0') {
        // Move to next command
        current_command++;
        if (command_sequence[current_command][0] == '\0') {
            current_command = 0; // Restart sequence
        }
        current_char = 0;
        return '\n';
    }
    
    return cmd[current_char++];
}

int keyboard_available(void) {
    // Simulate always having input available for demo
    return 1;
}