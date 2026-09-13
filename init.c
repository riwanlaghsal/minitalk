/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_forks(t_table *table)
{
	int	i;

	i = 0;
	table->forks = malloc(sizeof(pthread_mutex_t) * table->nb_philo);
	if (table->forks == NULL)
		return (0);
	while (i < table->nb_philo)
	{
		if (pthread_mutex_init(&table->forks[i], NULL))
		{
			while (i - 1 >= 0)
				pthread_mutex_destroy(&table->forks[--i]);
			free(table->forks);
			table->forks = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

void	assign_forks(t_table *table, int i)
{
	t_philo	*p;

	p = &table->philos[i];
	if (i % 2 == 0)
	{
		p->first_fork = &table->forks[(i + 1) % table->nb_philo];
		p->second_fork = &table->forks[i];
	}
	else
	{
		p->second_fork = &table->forks[(i + 1) % table->nb_philo];
		p->first_fork = &table->forks[i];
	}
}

void	init_philos(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		table->philos[i].id = i + 1;
		table->philos[i].meals_eaten = 0;
		table->philos[i].last_meal = 0;
		table->philos[i].table = table;
		assign_forks(table, i);
		i++;
	}
}

int	init_table(t_table *table)
{
	if (pthread_mutex_init(&table->print, NULL))
		return (error_msg("mutex init failed"));
	if (pthread_mutex_init(&table->data, NULL))
	{
		pthread_mutex_destroy(&table->print);
		return (error_msg("mutex init failed"));
	}
	if (!init_forks(table))
	{
		pthread_mutex_destroy(&table->print);
		pthread_mutex_destroy(&table->data);
		return (error_msg("fork allocation failed"));
	}
	table->philos = malloc(sizeof(t_philo) * table->nb_philo);
	if (!table->philos)
	{
		destroy_table(table);
		return (error_msg("philos allocation failed"));
	}
	init_philos(table);
	return (0);
}

void	destroy_table(t_table *table)
{
	int	i;

	if (table->forks)
	{
		i = 0;
		while (i < table->nb_philo)
			pthread_mutex_destroy(&table->forks[i++]);
		free(table->forks);
	}
	pthread_mutex_destroy(&table->print);
	pthread_mutex_destroy(&table->data);
	free(table->philos);
}
