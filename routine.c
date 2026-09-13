/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, char *status)
{
	long	ts;

	pthread_mutex_lock(&philo->table->print);
	if (!is_stopped(philo->table))
	{
		ts = get_time_ms() - philo->table->start_time;
		printf("%ld %d %s\n", ts, philo->id, status);
	}
	pthread_mutex_unlock(&philo->table->print);
}

void	*lone_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, "has taken a fork");
	while (!is_stopped(philo->table))
		ft_usleep(1);
	pthread_mutex_unlock(philo->first_fork);
	return (NULL);
}

void	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(philo->second_fork);
	print_status(philo, "has taken a fork");
}

void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->table->data);
	philo->last_meal = get_time_ms();
	pthread_mutex_unlock(&philo->table->data);
	print_status(philo, "is eating");
	ft_usleep(philo->table->time_to_eat);
	pthread_mutex_lock(&philo->table->data);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->table->data);
	pthread_mutex_unlock(philo->second_fork);
	pthread_mutex_unlock(philo->first_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->table->nb_philo == 1)
		return (lone_philo(philo));
	if (philo->id % 2 == 0)
		ft_usleep(philo->table->time_to_eat);
	while (!is_stopped(philo->table) && !is_full(philo))
	{
		take_forks(philo);
		eat(philo);
		print_status(philo, "is sleeping");
		ft_usleep(philo->table->time_to_sleep);
		print_status(philo, "is thinking");
		if (philo->table->nb_philo % 2)
			ft_usleep(philo->table->time_to_eat / 2);
	}
	return (NULL);
}
