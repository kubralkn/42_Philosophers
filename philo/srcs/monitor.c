/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:12:48 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:34:31 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"
#include <stdio.h>

int	simulation_should_stop(t_dining *dining)
{
	int	should_stop;

	pthread_mutex_lock(&dining->stop_lock);
	should_stop = dining->simulation_stop;
	pthread_mutex_unlock(&dining->stop_lock);
	return (should_stop);
}

void	set_simulation_stop(t_dining *dining, int value)
{
	pthread_mutex_lock(&dining->stop_lock);
	dining->simulation_stop = value;
	pthread_mutex_unlock(&dining->stop_lock);
}

static int	check_if_dead(t_dining *dining, t_philosopher *philo)
{
	unsigned long	current_time;
	unsigned long	time_since_last_meal;

	pthread_mutex_lock(&dining->meal_lock);
	current_time = get_current_time();
	time_since_last_meal = time_diff(philo->last_meal_time, current_time);
	if (time_since_last_meal > (unsigned long)dining->time_to_die)
	{
		pthread_mutex_unlock(&dining->meal_lock);
		set_simulation_stop(dining, TRUE);
		pthread_mutex_lock(&dining->write_lock);
		printf("%lu %d %s\n", time_diff(dining->start_time, current_time),
			philo->id, MSG_DIED);
		pthread_mutex_unlock(&dining->write_lock);
		return (TRUE);
	}
	pthread_mutex_unlock(&dining->meal_lock);
	return (FALSE);
}

static int	check_if_all_ate(t_dining *dining)
{
	int	i;
	int	all_ate;

	if (dining->meals_limit < 0)
		return (FALSE);
	pthread_mutex_lock(&dining->meal_lock);
	i = 0;
	all_ate = TRUE;
	while (i < dining->philo_count)
	{
		if (dining->philosophers[i].meals_eaten < dining->meals_limit)
		{
			all_ate = FALSE;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&dining->meal_lock);
	return (all_ate);
}

void	monitor_philosophers(t_dining *dining)
{
	int	i;

	while (!simulation_should_stop(dining))
	{
		i = 0;
		while (i < dining->philo_count && !simulation_should_stop(dining))
		{
			if (check_if_dead(dining, &dining->philosophers[i]))
				return ;
			i++;
		}
		if (check_if_all_ate(dining))
		{
			set_simulation_stop(dining, TRUE);
			return ;
		}
		mini_sleep(1);
	}
}
