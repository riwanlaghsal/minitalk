/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	error_msg(char *msg)
{
	int	len;

	len = ft_strlen(msg);
	write(2, "Error: ", 7);
	write(2, msg, len);
	write(2, "\n", 1);
	return (1);
}

int	fill_values(long *val, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!ft_atoi_safe(argv[i], &val[i - 1]))
			return (0);
		i++;
	}
	return (1);
}

int	parse_args(t_table *table, int argc, char **argv)
{
	long	val[5];

	if (!fill_values(val, argc, argv))
		return (error_msg("arguments must be positive integers"));
	if (val[0] <= 0 || val[1] <= 0 || val[2] <= 0 || val[3] <= 0)
		return (error_msg("arguments must be greater than 0"));
	if (argc == 6 && val[4] <= 0)
		return (error_msg("meal count must be greater than 0"));
	table->nb_philo = (int)val[0];
	table->time_to_die = val[1];
	table->time_to_eat = val[2];
	table->time_to_sleep = val[3];
	table->must_eat = -1;
	if (argc == 6)
		table->must_eat = (int)val[4];
	table->stop = 0;
	table->start_time = 0;
	table->forks = NULL;
	table->philos = NULL;
	return (0);
}
