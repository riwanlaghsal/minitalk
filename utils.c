/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000));
}

void	ft_usleep(long ms)
{
	long	start;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
		usleep(200);
}

int	ft_atoi_safe(const char *str, long *out)
{
	int		i;
	long	n;

	n = 0;
	i = 0;
	if (str[i] == '-')
		return (0);
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			n = n * 10 + (str[i] - '0');
			if (n > 2147483647)
				return (0);
			i++;
		}
		else
			return (0);
	}
	*out = n;
	return (1);
}

int	is_stopped(t_table *table)
{
	int	stop;

	pthread_mutex_lock(&table->data);
	stop = table->stop;
	pthread_mutex_unlock(&table->data);
	return (stop);
}

int	is_full(t_philo *philo)
{
	int	full;

	if (philo->table->must_eat <= 0)
		return (0);
	pthread_mutex_lock(&philo->table->data);
	full = (philo->meals_eaten >= philo->table->must_eat);
	pthread_mutex_unlock(&philo->table->data);
	return (full);
}
