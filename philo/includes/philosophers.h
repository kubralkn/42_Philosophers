/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kalkan <kalkan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:12:57 by kalkan            #+#    #+#             */
/*   Updated: 2025/07/23 13:35:30 by kalkan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdlib.h>
# include <pthread.h>

# define FAIL 1
# define SUCCESS 0
# define TRUE 1
# define FALSE 0

# define MSG_FORK "has taken a fork"
# define MSG_EAT "is eating"
# define MSG_SLEEP "is sleeping"
# define MSG_THINK "is thinking"
# define MSG_DIED "died"

# define ERR_ARGS "Error: Invalid arguments\n"
# define ERR_MUTEX "Error: Mutex initialization failed\n"
# define ERR_THREAD "Error: Thread creation failed\n"
# define ERR_MALLOC "Error: Memory allocation failed\n"

# define RESET "\033[0m"
# define SOFT_PINK "\033[38;5;219m"
# define HOT_PINK "\033[38;5;205m" 
# define LIGHT_PINK "\033[38;5;225m"
# define ROSE_GOLD "\033[38;5;224m"
# define MAGENTA_PINK "\033[38;5;212m"
# define BOLD_RED "\033[31;1m"
# define BOLD "\033[1m"

typedef struct s_philosopher
{
	int				id;
	int				meals_eaten;
	int				left_fork_id;
	int				right_fork_id;
	unsigned long	last_meal_time;
	pthread_t		thread_id;
	struct s_dining	*dining;
}	t_philosopher;

typedef struct s_dining
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_limit;
	int				simulation_stop;
	unsigned long	start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	stop_lock;
	t_philosopher	*philosophers;
}	t_dining;

int				init_dining(t_dining *dining, int argc, char **argv);
int				destroy_mutexes(t_dining *dining);
int				is_valid_number(char *str);

int				ft_atoi(const char *str);
void			ft_putstr_fd(char *s, int fd);
int				ft_strlen(const char *s);
int				ft_isdigit(int c);
void			*ft_memset(void *ptr, int value, size_t num);

int				ft_strcmp(const char *s1, const char *s2);
unsigned long	get_current_time(void);
unsigned long	time_diff(unsigned long start, unsigned long end);
void			mini_sleep(unsigned long sleep_time);

int				start_simulation(t_dining *dining);
void			end_simulation(t_dining *dining);

int				philosopher_eat(t_philosopher *philo);
int				philosopher_sleep_and_think(t_philosopher *philo);

void			monitor_philosophers(t_dining *dining);
int				simulation_should_stop(t_dining *dining);
void			set_simulation_stop(t_dining *dining, int value);

void			print_status(t_dining *dining, int philo_id, char *message);
#endif 