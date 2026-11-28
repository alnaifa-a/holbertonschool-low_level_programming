#ifndef VARIADIC_FUNCTIONS_H
#define VARIADIC_FUNCTIONS_H

#include <stdarg.h>
#include <stdio.h>

/**
 * struct printer - links a format character to a printing function
 * @c: the format character
 * @f: the function that prints the matching argument
 */
typedef struct printer
{
	char c;
	void (*f)(va_list *args);
} printer_t;

int _putchar(char c);
int sum_them_all(const unsigned int n, ...);
void print_numbers(const char *separator, const unsigned int n, ...);
void print_strings(const char *separator, const unsigned int n, ...);
void print_char(va_list *args);
void print_int(va_list *args);
void print_float(va_list *args);
void print_string(va_list *args);
void print_all(const char * const format, ...);

#endif /* VARIADIC_FUNCTIONS_H */
