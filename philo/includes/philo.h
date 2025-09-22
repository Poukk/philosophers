/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:20:15 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:22:23 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# define _GNU_SOURCE

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <stdbool.h>
# include <limits.h>
# include <errno.h>
# include <stdint.h>

# define MAX_PHILOSOPHERS	200
# define MIN_TIME_MS		60
# define DEATH_CHECK_FREQ	1000

# define RED				"\033[31m"
# define GREEN				"\033[32m"
# define YELLOW				"\033[33m"
# define BLUE				"\033[34m"
# define MAGENTA			"\033[35m"
# define CYAN				"\033[36m"
# define WHITE				"\033[37m"
# define RESET				"\033[0m"

typedef struct s_fork
{
	int				id;
	pthread_mutex_t	mutex;
}	t_fork;

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	long			last_meal_time;
	long			meal_count;
	bool			is_full;
	pthread_mutex_t	meal_mutex;
	pthread_t		thread;
	t_fork			*l_fork;
	t_fork			*r_fork;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				philo_count;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			max_meals;
	bool			simulation_end;
	int				full_philosophers;
	long			start_time;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	monitor_mutex;
	t_fork			*forks;
	t_philo			*philos;
	pthread_t		monitor_thread;
	bool			debug_mode;
}	t_data;

typedef enum e_error
{
	ERROR_NONE = 0,
	ERROR_ARGS = 1,
	ERROR_MALLOC = 2,
	ERROR_MUTEX_INIT = 3,
	ERROR_MUTEX_DESTROY = 4,
	ERROR_MUTEX_LOCK = 5,
	ERROR_MUTEX_UNLOCK = 6,
	ERROR_THREAD_CREATE = 7,
	ERROR_THREAD_JOIN = 8,
	ERROR_INVALID_INPUT = 9
}	t_error;

typedef enum e_action
{
	ACTION_FORK,
	ACTION_EAT,
	ACTION_SLEEP,
	ACTION_THINK,
	ACTION_DIED
}	t_action;

bool			parse_arguments(int argc, char **argv, t_data *data);
bool			validate_parameters(t_data *data);
void			print_usage(void);
int				main(int argc, char **argv);

bool			init_data(t_data *data);
bool			init_mutexes(t_data *data);
bool			init_forks(t_data *data);
bool			init_philosophers(t_data *data);
bool			assign_forks(t_data *data);

void			*philosopher_routine(void *arg);
void			*single_philosopher_routine(void *arg);
bool			take_forks(t_philo *philo);
void			eat(t_philo *philo);
void			release_forks(t_philo *philo);
void			_sleep(t_philo *philo);
void			think(t_philo *philo);
bool			should_stop(t_philo *philo);
void			update_meal_data(t_philo *philo);

void			*monitor_routine(void *arg);
bool			check_philosopher_death(t_philo *philo);
bool			check_all_full(t_data *data);
void			end_simulation(t_data *data);

bool			start_simulation(t_data *data);
bool			create_philosopher_threads(t_data *data);
bool			create_monitor_thread(t_data *data);
void			join_all_threads(t_data *data);
bool			is_simulation_end(t_data *data);

void			precise_usleep(long duration_ms, t_data *data);
long			time_since_start(t_data *data);
void			precise_sleep(long duration_ms);
long			get_time_ms(void);

void			safe_print(t_data *data, int philo_id, t_action action);
void			safe_print_death(t_data *data, int philo_id);

void			cleanup_mutexes(t_data *data);
void			cleanup_memory(t_data *data);
void			cleanup_all(t_data *data);

long			ft_atol(const char *str);
void			*ft_calloc(size_t count, size_t size);
bool			validate_positive_number(const char *str);
t_error			safe_mutex_init(pthread_mutex_t *mutex);
t_error			safe_mutex_destroy(pthread_mutex_t *mutex);
t_error			safe_mutex_lock(pthread_mutex_t *mutex);
t_error			safe_mutex_unlock(pthread_mutex_t *mutex);

#endif
