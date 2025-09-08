/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:12:40 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:21:44 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"
#include <stdio.h>

void	print_status(t_dining *dining, int philo_id, char *message)
{
	unsigned long	current_time;
	unsigned long	timestamp;

	if (!simulation_should_stop(dining))
	{
		pthread_mutex_lock(&dining->write_lock);
		if (!simulation_should_stop(dining))
		{
			current_time = get_current_time();
			timestamp = time_diff(dining->start_time, current_time);
			if (ft_strcmp(message, MSG_FORK) == 0)
				printf("%lu %d %s\n", timestamp, philo_id, message);
			else if (ft_strcmp(message, MSG_EAT) == 0)
				printf("%lu %d %s\n", timestamp, philo_id, message);
			else if (ft_strcmp(message, MSG_SLEEP) == 0)
				printf("%lu %d %s\n", timestamp, philo_id, message);
			else if (ft_strcmp(message, MSG_THINK) == 0)
				printf("%lu %d %s\n", timestamp, philo_id, message);
			else if (ft_strcmp(message, MSG_DIED) == 0)
				printf("%lu %d %s\n", timestamp, philo_id, message);
			else
				printf("%lu %d %s\n", timestamp, philo_id, message);
		}
		pthread_mutex_unlock(&dining->write_lock);
	}
}

int	main(int argc, char **argv)
{
	t_dining	dining;

	if (argc < 5 || argc > 6)
	{
		ft_putstr_fd(ERR_ARGS, 2);
		return (FAIL);
	}
	if (init_dining(&dining, argc, argv) != SUCCESS)
		return (FAIL);
	if (start_simulation(&dining) != SUCCESS)
	{
		end_simulation(&dining);
		return (FAIL);
	}
	end_simulation(&dining);
	return (SUCCESS);
}
