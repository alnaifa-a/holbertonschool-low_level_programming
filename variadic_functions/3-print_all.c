#include "variadic_functions.h"

/**
 * print_char - prints a char argument
 * @args: pointer to the list of arguments
 *
 * Return: Nothing.
 */
void print_char(va_list *args)
{
	printf("%c", va_arg(*args, int));
}

/**
 * print_int - prints an int argument
 * @args: pointer to the list of arguments
 *
 * Return: Nothing.
 */
void print_int(va_list *args)
{
	printf("%d", va_arg(*args, int));
}

/**
 * print_float - prints a float argument
 * @args: pointer to the list of arguments
 *
 * Return: Nothing.
 */
void print_float(va_list *args)
{
	printf("%f", va_arg(*args, double));
}

/**
 * print_string - prints a string argument, or (nil) if it is NULL
 * @args: pointer to the list of arguments
 *
 * Return: Nothing.
 */
void print_string(va_list *args)
{
	char *s;

	s = va_arg(*args, char *);
	if (!s)
		s = "(nil)";
	printf("%s", s);
}

/**
 * print_all - prints anything, followed by a new line
 * @format: list of the types of the arguments passed to the function
 *
 * Return: Nothing.
 */
void print_all(const char * const format, ...)
{
	printer_t ops[] = {
		{'c', print_char},
		{'i', print_int},
		{'f', print_float},
		{'s', print_string},
		{'\0', NULL}
	};
	va_list args;
	int i = 0, j;
	char *sep = "";

	va_start(args, format);
	while (format && format[i])
	{
		j = 0;
		while (ops[j].c && ops[j].c != format[i])
			j++;
		if (ops[j].c)
		{
			printf("%s", sep);
			ops[j].f(&args);
			sep = ", ";
		}
		i++;
	}
	va_end(args);

	printf("\n");
}
