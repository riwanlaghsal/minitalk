/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <rlaghsal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 19:55:00 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/09/08 19:55:00 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;
	int		ret;

	if (argc != 5 && argc != 6)
		return (error_msg("usage: n_philo t_die t_eat t_sleep [n_meals]"));
	if (parse_args(&table, argc, argv))
		return (1);
	if (init_table(&table))
		return (1);
	ret = run_simulation(&table);
	destroy_table(&table);
	return (ret);
}
