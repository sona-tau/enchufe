#include <stdio.h>
#include <stdarg.h>

void log_info(const char* format, ...) {
	printf("[INFO]: ");

	va_list list;
	va_start(list, format);
	vprintf(format, list);
	va_end(list);
}

void log_error(const char* format, ...) {
	fprintf(stderr, "[ERROR]: ");

	va_list list;
	va_start(list, format);
	vfprintf(stderr, format, list);
	va_end(list);
}

void log_warn(const char* format, ...) {
	printf("[WARN]: ");

	va_list list;
	va_start(list, format);
	vprintf(format, list);
	va_end(list);
}
