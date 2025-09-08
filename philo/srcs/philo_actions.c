/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:13:11 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:18:23 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

static void	determine_fork_order(t_philosopher *philo, int *first_fork,
	int *second_fork)
{
	if (philo->left_fork_id < philo->right_fork_id)
	{
		*first_fork = philo->left_fork_id;
		*second_fork = philo->right_fork_id;
	}
	else
	{
		*first_fork = philo->right_fork_id;
		*second_fork = philo->left_fork_id;
	}
}

static int	philosopher_try_to_eat(t_philosopher *philo, int *first_fork,
	int *second_fork)
{
	t_dining	*dining;

	dining = philo->dining;
	determine_fork_order(philo, first_fork, second_fork);
	if (simulation_should_stop(dining))
		return (FAIL);
	pthread_mutex_lock(&dining->forks[*first_fork]);
	print_status(dining, philo->id, MSG_FORK);
	pthread_mutex_lock(&dining->forks[*second_fork]);
	print_status(dining, philo->id, MSG_FORK);
	return (SUCCESS);
}

static void	philosopher_finish_eating(t_philosopher *philo, int first_fork,
	int second_fork)
{
	t_dining	*dining;

	dining = philo->dining;
	mini_sleep(dining->time_to_eat);
	print_status(dining, philo->id, MSG_EAT);
	pthread_mutex_lock(&dining->meal_lock);
	philo->last_meal_time = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&dining->meal_lock);
	pthread_mutex_unlock(&dining->forks[second_fork]);
	pthread_mutex_unlock(&dining->forks[first_fork]);
}

int	philosopher_eat(t_philosopher *philo)
{
	int	first_fork;
	int	second_fork;

	if (philosopher_try_to_eat(philo, &first_fork, &second_fork))
		return (FAIL);
	philosopher_finish_eating(philo, first_fork, second_fork);
	return (SUCCESS);
}

int	philosopher_sleep_and_think(t_philosopher *philo)
{
	t_dining	*dining;

	dining = philo->dining;
	if (simulation_should_stop(dining))
		return (FAIL);
	print_status(dining, philo->id, MSG_SLEEP);
	mini_sleep(dining->time_to_sleep);
	if (simulation_should_stop(dining))
		return (FAIL);
	print_status(dining, philo->id, MSG_THINK);
	if (dining->philo_count % 2 == 1)
		mini_sleep(1);
	return (SUCCESS);
}
