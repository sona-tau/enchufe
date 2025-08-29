#include <stdio.h>

void log_info(const char* str) { printf("[INFO]: %s\n", str); }
void log_error(const char* str) { printf("[ERROR]: %s\n", str); }
void log_WARN(const char* str) { printf("[WARN]: %s\n", str); }
