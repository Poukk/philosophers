/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:01:36 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:23:43 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	init_data(t_data *data)
{
	data->simulation_end = false;
	data->full_philosophers = 0;
	data->start_time = get_time_ms();
	data->debug_mode = false;
	data->forks = NULL;
	data->philos = NULL;
	if (!init_mutexes(data))
		return (false);
	if (!init_forks(data))
	{
		cleanup_mutexes(data);
		return (false);
	}
	if (!init_philosophers(data))
	{
		cleanup_mutexes(data);
		cleanup_memory(data);
		return (false);
	}
	if (!assign_forks(data))
	{
		cleanup_all(data);
		return (false);
	}
	return (true);
}

bool	init_mutexes(t_data *data)
{
	if (safe_mutex_init(&data->print_mutex) != ERROR_NONE)
		return (false);
	if (safe_mutex_init(&data->state_mutex) != ERROR_NONE)
	{
		safe_mutex_destroy(&data->print_mutex);
		return (false);
	}
	if (safe_mutex_init(&data->monitor_mutex) != ERROR_NONE)
	{
		safe_mutex_destroy(&data->print_mutex);
		safe_mutex_destroy(&data->state_mutex);
		return (false);
	}
	return (true);
}

bool	init_forks(t_data *data)
{
	int	i;

	data->forks = ft_calloc(data->philo_count, sizeof(t_fork));
	if (!data->forks)
		return (false);
	i = 0;
	while (i < data->philo_count)
	{
		data->forks[i].id = i;
		if (safe_mutex_init(&data->forks[i].mutex) != ERROR_NONE)
		{
			while (--i >= 0)
				safe_mutex_destroy(&data->forks[i].mutex);
			free(data->forks);
			data->forks = NULL;
			return (false);
		}
		i++;
	}
	return (true);
}

bool	init_philosophers(t_data *data)
{
	int	i;

	data->philos = ft_calloc(data->philo_count, sizeof(t_philo));
	if (!data->philos)
		return (false);
	i = 0;
	while (i < data->philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].last_meal_time = data->start_time;
		data->philos[i].meal_count = 0;
		data->philos[i].is_full = false;
		data->philos[i].data = data;
		if (safe_mutex_init(&data->philos[i].meal_mutex) != ERROR_NONE)
		{
			while (--i >= 0)
				safe_mutex_destroy(&data->philos[i].meal_mutex);
			free(data->philos);
			data->philos = NULL;
			return (false);
		}
		i++;
	}
	return (true);
}

bool	assign_forks(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		if (data->philo_count == 1)
		{
			data->philos[i].l_fork = &data->forks[0];
			data->philos[i].r_fork = NULL;
		}
		else if (i % 2 == 0)
		{
			data->philos[i].l_fork = &data->forks[i];
			data->philos[i].r_fork = &data->forks[(i + 1) % data->philo_count];
		}
		else
		{
			data->philos[i].l_fork = &data->forks[(i + 1) % data->philo_count];
			data->philos[i].r_fork = &data->forks[i];
		}
		i++;
	}
	return (true);
}
