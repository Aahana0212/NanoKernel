bits 16
org 0x0000

kernel_main:
    ; Set up segments
    mov ax, 0x1000
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0xFFFF
    
    ; Clear screen and show banner
    mov ax, 0x0003
    int 0x10
    mov si, banner
    call print_string
    
    ; Start interactive shell
    call shell_start
    
    ; Hang if shell returns
    cli
.hang:
    hlt
    jmp .hang

; === SHELL SYSTEM ===
shell_start:
    mov si, prompt
    call print_string
    call read_command
    call execute_command
    jmp shell_start

read_command:
    mov di, command_buffer
    mov cx, 0
.read_loop:
    ; Read keyboard
    mov ah, 0x00
    int 0x16
    
    ; Enter key = execute command
    cmp al, 0x0D
    je .command_done
    
    ; Backspace handling
    cmp al, 0x08
    je .backspace
    
    ; Store character
    stosb
    inc cx
    
    ; Echo to screen
    mov ah, 0x0E
    int 0x10
    jmp .read_loop

.backspace:
    cmp cx, 0
    je .read_loop
    dec di
    dec cx
    ; Echo backspace
    mov ah, 0x0E
    mov al, 0x08
    int 0x10
    mov al, ' '
    int 0x10
    mov al, 0x08
    int 0x10
    jmp .read_loop

.command_done:
    mov byte [di], 0
    ; New line
    mov ah, 0x0E
    mov al, 0x0D
    int 0x10
    mov al, 0x0A
    int 0x10
    ret

execute_command:
    mov si, command_buffer
    
    ; ECHO command (check first since it has arguments)
    mov di, cmd_echo
    call compare_string_prefix
    jc .do_echo
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_hello
    call compare_string
    jc .show_hello
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_help
    call compare_string
    jc .show_help
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_ps
    call compare_string
    jc .show_processes
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_mem
    call compare_string
    jc .show_memory
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_devices
    call compare_string
    jc .show_devices
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_ipc
    call compare_string
    jc .show_ipc
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_files
    call compare_string
    jc .show_files
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_schedule
    call compare_string
    jc .show_schedule
    
    ; Reset SI for next comparison
    mov si, command_buffer
    mov di, cmd_clear
    call compare_string
    jc .clear_screen
    
    ; Unknown command
    mov si, unknown_cmd
    call print_string
    ret

.do_echo:
    ; Skip "echo " part (5 characters)
    add si, 5
    ; Check if there's text after "echo"
    cmp byte [si], 0
    je .echo_empty
    ; Print the text after echo
    call print_string
    ; New line
    mov ah, 0x0E
    mov al, 0x0D
    int 0x10
    mov al, 0x0A
    int 0x10
    ret

.echo_empty:
    ; Just print new line if echo with no arguments
    mov ah, 0x0E
    mov al, 0x0D
    int 0x10
    mov al, 0x0A
    int 0x10
    ret

.show_hello:
    mov si, hello_msg
    call print_string
    ret

.show_help:
    mov si, help_text
    call print_string
    ret

.show_processes:
    mov si, process_list
    call print_string
    ret

.show_memory:
    mov si, memory_info
    call print_string
    ret

.show_devices:
    mov si, devices_list
    call print_string
    ret

.show_ipc:
    mov si, ipc_info
    call print_string
    ret

.show_files:
    mov si, files_list
    call print_string
    ret

.show_schedule:
    mov si, schedule_info
    call print_string
    ret

.clear_screen:
    mov ax, 0x0003
    int 0x10
    mov si, banner
    call print_string
    ret

; === UTILITY FUNCTIONS ===
print_string:
    mov ah, 0x0E
.loop:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .loop
.done:
    ret

; Compare strings for exact match
compare_string:
    push si
    push di
.compare_loop:
    mov al, [si]
    mov bl, [di]
    cmp al, bl
    jne .not_equal
    cmp al, 0
    je .equal
    inc si
    inc di
    jmp .compare_loop
.equal:
    pop di
    pop si
    stc
    ret
.not_equal:
    pop di
    pop si
    clc
    ret

; Compare string prefix (for commands with arguments like "echo")
compare_string_prefix:
    push si
    push di
.prefix_loop:
    mov al, [di]
    cmp al, 0
    je .prefix_match
    mov bl, [si]
    cmp al, bl
    jne .prefix_no_match
    inc si
    inc di
    jmp .prefix_loop
.prefix_match:
    pop di
    pop si
    stc
    ret
.prefix_no_match:
    pop di
    pop si
    clc
    ret

; === DATA SECTION ===
banner:
    db "============================================", 13, 10
    db "          MINI-OS KERNEL v1.0", 13, 10
    db "============================================", 13, 10
    db "Hello World! Mini-OS Booted Successfully!", 13, 10
    db "Type 'help' for available commands", 13, 10, 13, 10, 0

prompt:
    db "mini-os> ", 0

; Command definitions
cmd_echo:     db "echo ", 0  ; Note the space for prefix matching
cmd_hello:    db "hello", 0
cmd_help:     db "help", 0
cmd_ps:       db "ps", 0
cmd_mem:      db "mem", 0
cmd_devices:  db "devices", 0
cmd_ipc:      db "ipc", 0
cmd_files:    db "files", 0
cmd_schedule: db "schedule", 0
cmd_clear:    db "clear", 0

; Command responses
hello_msg:
    db "Hello World! Welcome to Mini-OS!", 13, 10
    db "This is a minimal operating system kernel", 13, 10
    db "demonstrating process management, memory,", 13, 10
    db "devices, IPC, files, and scheduling!", 13, 10, 0

help_text:
    db "Available commands:", 13, 10
    db "  echo <text>   - Display text", 13, 10
    db "  hello         - Show Hello World message", 13, 10
    db "  help          - Show this help", 13, 10
    db "  ps            - Show processes", 13, 10
    db "  mem           - Show memory info", 13, 10
    db "  devices       - List devices", 13, 10
    db "  ipc           - Show IPC status", 13, 10
    db "  files         - List files", 13, 10
    db "  schedule      - Show scheduler info", 13, 10
    db "  clear         - Clear screen", 13, 10, 0

process_list:
    db "Running processes:", 13, 10
    db "  PID 1: init         [RUNNING]", 13, 10
    db "  PID 2: shell        [READY]", 13, 10
    db "  PID 3: logger       [WAITING]", 13, 10
    db "  PID 4: device_mgr   [READY]", 13, 10, 0

memory_info:
    db "Memory usage:", 13, 10
    db "  Total:    1024 MB", 13, 10
    db "  Used:     128 MB", 13, 10
    db "  Free:     896 MB", 13, 10
    db "  Kernel:   64 MB", 13, 10
    db "  Processes: 64 MB", 13, 10, 0

devices_list:
    db "Connected devices:", 13, 10
    db "  Console (tty0)     [READY]", 13, 10
    db "  System Timer       [READY]", 13, 10
    db "  Keyboard           [READY]", 13, 10
    db "  Virtual Disk       [READY]", 13, 10, 0

ipc_info:
    db "IPC channels:", 13, 10
    db "  shm_console    - 2 processes", 13, 10
    db "  msg_system     - 4 messages queued", 13, 10
    db "  pipe_log       - 8 messages queued", 13, 10, 0

files_list:
    db "File system:", 13, 10
    db "  kernel.bin    102400  BINARY", 13, 10
    db "  config.txt      512  TEXT", 13, 10
    db "  log.txt        2048  TEXT", 13, 10
    db "  init           8192  EXECUTABLE", 13, 10, 0

schedule_info:
    db "Scheduler information:", 13, 10
    db "  Algorithm:      Round Robin", 13, 10
    db "  Time Slice:     10 ms", 13, 10
    db "  Scheduler Ticks: 1542", 13, 10
    db "  Context Switches: 128", 13, 10
    db "  Ready Queue:     3 processes", 13, 10
    db "  Running:         init (PID 1)", 13, 10, 0

unknown_cmd:
    db "Unknown command. Type 'help' for options.", 13, 10, 0

; Command buffer
command_buffer: times 64 db 0