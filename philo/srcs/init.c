/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:12:34 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:33:10 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

static int	validate_arguments(t_dining *dining)
{
	if (dining->philo_count <= 0 || dining->philo_count > 200)
		return (FAIL);
	if (dining->time_to_die <= 0)
		return (FAIL);
	if (dining->time_to_eat <= 0)
		return (FAIL);
	if (dining->time_to_sleep <= 0)
		return (FAIL);
	if (dining->meals_limit == 0)
		return (FAIL);
	return (SUCCESS);
}

static int	parse_arguments(t_dining *dining, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (is_valid_number(argv[i]) == FAIL)
			return (FAIL);
		i++;
	}
	dining->philo_count = ft_atoi(argv[1]);
	dining->time_to_die = ft_atoi(argv[2]);
	dining->time_to_eat = ft_atoi(argv[3]);
	dining->time_to_sleep = ft_atoi(argv[4]);
	dining->meals_limit = -1;
	if (argc == 6)
		dining->meals_limit = ft_atoi(argv[5]);
	return (validate_arguments(dining));
}

static int	init_mutexes(t_dining *dining)
{
	int	i;

	dining->forks = malloc(sizeof(pthread_mutex_t) * dining->philo_count);
	if (!dining->forks)
		return (FAIL);
	i = 0;
	while (i < dining->philo_count)
	{
		if (pthread_mutex_init(&dining->forks[i], NULL) != 0)
			return (FAIL);
		i++;
	}
	if (pthread_mutex_init(&dining->write_lock, NULL) != 0)
		return (FAIL);
	if (pthread_mutex_init(&dining->meal_lock, NULL) != 0)
		return (FAIL);
	if (pthread_mutex_init(&dining->stop_lock, NULL) != 0)
		return (FAIL);
	return (SUCCESS);
}

static int	init_philosophers(t_dining *dining)
{
	int	i;

	dining->philosophers = malloc(sizeof(t_philosopher) * dining->philo_count);
	if (!dining->philosophers)
		return (FAIL);
	i = 0;
	while (i < dining->philo_count)
	{
		dining->philosophers[i].id = i + 1;
		dining->philosophers[i].meals_eaten = 0;
		dining->philosophers[i].left_fork_id = i;
		dining->philosophers[i].right_fork_id = (i + 1) % dining->philo_count;
		dining->philosophers[i].dining = dining;
		i++;
	}
	return (SUCCESS);
}

int	init_dining(t_dining *dining, int argc, char **argv)
{
	ft_memset(dining, 0, sizeof(t_dining));
	dining->simulation_stop = FALSE;
	if (parse_arguments(dining, argc, argv) != SUCCESS)
	{
		ft_putstr_fd(ERR_ARGS, 2);
		return (FAIL);
	}
	if (init_mutexes(dining) != SUCCESS)
	{
		ft_putstr_fd(ERR_MUTEX, 2);
		return (FAIL);
	}
	if (init_philosophers(dining) != SUCCESS)
	{
		ft_putstr_fd(ERR_MALLOC, 2);
		destroy_mutexes(dining);
		return (FAIL);
	}
	return (SUCCESS);
}
