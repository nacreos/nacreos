#ifndef KERNEL_H
#define KERNEL_H

#define VGA_WIDTH 80
#define VGA_HEIGHT 20
void kernel_main();
void terminal_status_message(const char *str);
void terminal_error_message(const char *str);
void terminal_print(const char *str, char color);
void terminal_println(const char *str, char color);
#endif
