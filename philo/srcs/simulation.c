/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:13:16 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:35:26 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

static int	philo_control(t_philosopher *philo)
{
	t_dining	*dining;

	if (!philo)
		return (FAIL);
	dining = philo->dining;
	if (!dining)
		return (FAIL);
	pthread_mutex_lock(&dining->meal_lock);
	philo->last_meal_time = dining->start_time;
	pthread_mutex_unlock(&dining->meal_lock);
	if (dining->philo_count == 1)
	{
		print_status(dining, philo->id, MSG_FORK);
		mini_sleep(dining->time_to_die + 1);
		return (FAIL);
	}
	if (philo->id % 2 == 0)
		mini_sleep(1);
	return (SUCCESS);
}

static void	*philosopher_routine(void *arg)
{
	t_philosopher	*philo;
	t_dining		*dining;

	philo = (t_philosopher *)arg;
	if (philo_control(philo) == FAIL)
		return (NULL);
	dining = philo->dining;
	while (!simulation_should_stop(dining))
	{
		if (philosopher_eat(philo))
			break ;
		if (philosopher_sleep_and_think(philo))
			break ;
	}
	return (NULL);
}

int	start_simulation(t_dining *dining)
{
	int	i;

	dining->start_time = get_current_time();
	if (dining->start_time == 0)
		return (FAIL);
	i = 0;
	while (i < dining->philo_count)
	{
		dining->philosophers[i].last_meal_time = dining->start_time;
		if (pthread_create(&dining->philosophers[i].thread_id, NULL,
				philosopher_routine, &dining->philosophers[i]) != 0)
		{
			ft_putstr_fd(ERR_THREAD, 2);
			set_simulation_stop(dining, TRUE);
			while (--i >= 0)
				pthread_join(dining->philosophers[i].thread_id, NULL);
			return (FAIL);
		}
		i++;
	}
	monitor_philosophers(dining);
	return (SUCCESS);
}

void	end_simulation(t_dining *dining)
{
	int	i;

	i = 0;
	while (i < dining->philo_count)
	{
		pthread_join(dining->philosophers[i].thread_id, NULL);
		i++;
	}
	destroy_mutexes(dining);
	if (dining->philosophers)
		free(dining->philosophers);
	if (dining->forks)
		free(dining->forks);
}

int	destroy_mutexes(t_dining *dining)
{
	int	i;

	i = 0;
	while (i < dining->philo_count && dining->forks)
	{
		pthread_mutex_destroy(&dining->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&dining->write_lock);
	pthread_mutex_destroy(&dining->meal_lock);
	pthread_mutex_destroy(&dining->stop_lock);
	return (SUCCESS);
}
