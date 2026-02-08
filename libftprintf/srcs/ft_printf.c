/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 11:27:34 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/06 12:27:09 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>

size_t	conversion(const char *format, size_t *i, va_list *args)
{
	size_t	len;

	len = 0;
	if (format[(*i) + 1] == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (format[(*i) + 1] == 'd' || format[(*i) + 1] == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	else if (format[(*i) + 1] == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (format[(*i) + 1] == 'u')
		return (ft_print_ui(va_arg(*args, unsigned int)));
	else if (format[(*i) + 1] == 'x' || format[(*i) + 1] == 'X')
	{
		ft_print_hexa(format[(*i) + 1], va_arg(*args, unsigned int), &len);
		return (len);
	}
	else if (format[(*i) + 1] == '%')
		return (ft_putchar('%'));
	else if (format[(*i) + 1] == 'p')
		return (ft_print_ptr(va_arg(*args, void *)));
	else
		return (ft_putchar('%'));
}

int	ft_printf(const char *format, ...)
{
	size_t	i;
	size_t	size;
	va_list	args;

	if (!format)
		return (-1);
	i = 0;
	size = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] != '%')
			size += ft_putchar(format[i]);
		else
		{
			size += conversion(format, &i, &args);
			i++;
		}
		if (!format[i])
			break ;
		i++;
	}
	va_end(args);
	return (size);
}
/*
int main()
{
	int len;
	int i;

	i = -1;
	len = ft_printf("%i salut\n", i);
	printf("%i\n", len);
	len = printf("%i salut\n", i);
	printf("%i\n", len);
	
}*/
