/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	stop_and_announce(t_table *table, int id)
{
	pthread_mutex_lock(&table->data);
	table->stop = 1;
	pthread_mutex_unlock(&table->data);
	if (id <= 0)
		return ;
	pthread_mutex_lock(&table->print);
	printf("%ld %d died\n", get_time_ms() - table->start_time, id);
	pthread_mutex_unlock(&table->print);
}

int	check_death(t_table *table)
{
	int		i;
	t_philo	*p;

	i = 0;
	while (i < table->nb_philo)
	{
		p = &table->philos[i];
		pthread_mutex_lock(&table->data);
		if ((table->must_eat <= 0 || p->meals_eaten < table->must_eat)
			&& get_time_ms() - p->last_meal > table->time_to_die)
		{
			pthread_mutex_unlock(&table->data);
			stop_and_announce(table, p->id);
			return (1);
		}
		pthread_mutex_unlock(&table->data);
		i++;
	}
	return (0);
}

int	check_full(t_table *table)
{
	int	i;
	int	full;

	if (table->must_eat <= 0)
		return (0);
	i = 0;
	full = 0;
	pthread_mutex_lock(&table->data);
	while (i < table->nb_philo)
	{
		if (table->philos[i].meals_eaten >= table->must_eat)
			full++;
		i++;
	}
	pthread_mutex_unlock(&table->data);
	if (full != table->nb_philo)
		return (0);
	stop_and_announce(table, 0);
	return (1);
}

int	start_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		if (pthread_create(&table->philos[i].thread, NULL,
				philo_routine, &table->philos[i]))
			break ;
		i++;
	}
	if (i == table->nb_philo)
		return (1);
	pthread_mutex_lock(&table->data);
	table->stop = 1;
	pthread_mutex_unlock(&table->data);
	while (--i >= 0)
		pthread_join(table->philos[i].thread, NULL);
	return (0);
}

int	run_simulation(t_table *table)
{
	int	i;

	table->start_time = get_time_ms();
	i = 0;
	while (i < table->nb_philo)
	{
		table->philos[i].last_meal = table->start_time;
		i++;
	}
	if (!start_threads(table))
		return (error_msg("could not create threads"));
	while (!is_stopped(table))
	{
		if (check_death(table) || check_full(table))
			break ;
		usleep(500);
	}
	i = 0;
	while (i < table->nb_philo)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
	return (0);
}
