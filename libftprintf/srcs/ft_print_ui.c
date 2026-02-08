/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ui.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:19:56 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/07 14:10:50 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	recursive_print_ui(unsigned int nb, size_t *i)
{
	char	c;

	c = '0';
	if (nb >= 10)
	{
		*i += 1;
		recursive_print_ui(nb / 10, i);
	}
	c += nb % 10;
	write(1, &c, 1);
}

size_t	ft_print_ui(unsigned int nb)
{
	size_t			i;
	unsigned int	n;

	i = 0;
	n = nb;
	recursive_print_ui(n, &i);
	i++;
	return (i);
}
/*
#include <stdio.h>
int main(){
	size_t len = ft_putnbr(6546);
	printf("\n%i", len);
}*/
