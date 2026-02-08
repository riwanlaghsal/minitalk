/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 15:12:53 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/08 18:54:19 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	handler(int sig)
{
	int			bits[8];
	int			ch;
	static int	bit_count = 0;

	if (sig == SIGUSR1)
		bits[bit_count] = 0;
	else
		bits[bit_count] = 1;
	bit_count++;
	if (bit_count == 8)
	{
		ch = bits[0] + bits[1] * 2 + bits[2] * 4 + bits[3] * 8
			+ bits[4] * 16 + bits[5] * 32 + bits[6] * 64 + bits[7] * 128;
		write(1, (char *)&ch, 1);
		bit_count = 0;
	}
}

int	main(void)
{
	int	pid;

	pid = getpid();
	ft_printf("%i\n", pid);
	signal(SIGUSR1, handler);
	signal(SIGUSR2, handler);
	while (1)
		pause();
}
