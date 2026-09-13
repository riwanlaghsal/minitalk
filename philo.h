/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_table	t_table;

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	t_table			*table;
}	t_philo;

struct s_table
{
	int				nb_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	long			start_time;
	int				stop;
	pthread_mutex_t	print;
	pthread_mutex_t	data;
	pthread_mutex_t	*forks;
	t_philo			*philos;
};

int		error_msg(char *msg);
int		parse_args(t_table *table, int argc, char **argv);

long	get_time_ms(void);
void	ft_usleep(long ms);
int		ft_atoi_safe(const char *str, long *out);
int		is_stopped(t_table *table);
int		is_full(t_philo *philo);

int		init_table(t_table *table);
void	destroy_table(t_table *table);

void	print_status(t_philo *philo, char *status);
void	*philo_routine(void *arg);

int		run_simulation(t_table *table);

#endif
