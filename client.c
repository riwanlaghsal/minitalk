/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 17:19:25 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/08 17:19:26 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

int	send_bit(int server_pid, int bit)
{
	int	sig;

	if (bit == 0)
		sig = SIGUSR1;
	else
		sig = SIGUSR2;
	if (kill(server_pid, sig) == -1)
		return (-1);
	usleep(200);
	return (0);
}

int	send_string(int server_pid, size_t len, char *str)
{
	size_t	i;
	int		bit;
	int		j;
	char	c;

	i = 0;
	while (i <= len)
	{
		c = (unsigned char)str[i];
		j = 0;
		while (j < 8)
		{
			bit = (c >> j) & 1;
			if (send_bit(server_pid, bit) == -1)
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	int		server_pid;
	size_t	len;

	if (argc <= 2)
		return (1);
	server_pid = ft_atoi(argv[1]);
	len = ft_strlen(argv[2]);
	send_string(server_pid, len, argv[2]);
	return (0);
}
