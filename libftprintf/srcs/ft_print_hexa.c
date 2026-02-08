/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hexa.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:59:07 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/01/23 15:03:56 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_print_hexa(char format, unsigned int n, size_t *i)
{
	char	*base;

	if (format == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	if (n >= 16)
		ft_print_hexa(format, n / 16, i);
	ft_putchar(base[n % 16]);
	(*i)++;
}

/*int	main()
{
	size_t	i;

	i = 0;
	char *out = convert_hexa_x(45, &i);
	printf("%s", out);
}*/
