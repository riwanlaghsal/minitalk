/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:19:56 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/06 12:26:01 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	recursive_putnbr(long nb, size_t *i)
{
	char	c;

	c = '0';
	if (nb >= 10)
	{
		*i += 1;
		recursive_putnbr(nb / 10, i);
	}
	c += nb % 10;
	write(1, &c, 1);
}

size_t	ft_putnbr(int n)
{
	long	nb;
	size_t	i;

	i = 0;
	nb = n;
	if (nb < 0)
	{
		write(1, "-", 1);
		i++;
		nb *= -1;
	}
	recursive_putnbr(nb, &i);
	i++;
	return (i);
}
/*
#include <stdio.h>
int main(){
	size_t len = ft_putnbr(6546);
	printf("\n%i", len);
}*/
