/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 14:56:44 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/07 14:10:27 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

size_t	ft_print_addr(unsigned long n)
{
	size_t	count;
	char	*base;

	count = 0;
	base = "0123456789abcdef";
	if (n >= 16)
		count += ft_print_addr(n / 16);
	count += ft_putchar(base[n % 16]);
	return (count);
}

size_t	ft_print_ptr(void *ptr)
{
	size_t			count;
	unsigned long	addr;

	count = 0;
	if (!ptr)
		return (ft_putstr("(nil)"));
	addr = (unsigned long)ptr;
	count += ft_putstr("0x");
	count += ft_print_addr(addr);
	return (count);
}
