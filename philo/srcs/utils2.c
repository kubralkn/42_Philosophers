/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:13:26 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:29:09 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"
#include <sys/time.h>
#include <unistd.h>

int	is_valid_number(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (FAIL);
	if (str[0] == '+')
		i = 1;
	if (!str[i])
		return (FAIL);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (FAIL);
		i++;
	}
	return (SUCCESS);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

unsigned long	get_current_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

unsigned long	time_diff(unsigned long start, unsigned long end)
{
	if (end < start)
		return (0);
	return (end - start);
}

void	mini_sleep(unsigned long sleep_time)
{
	unsigned long	start_time;
	unsigned long	current_time;

	start_time = get_current_time();
	while (1)
	{
		current_time = get_current_time();
		if (time_diff(start_time, current_time) >= sleep_time)
			break ;
		usleep(50);
	}
}
