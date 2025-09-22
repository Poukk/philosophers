/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:01:13 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:21:27 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup_mutexes(t_data *data)
{
	int	i;

	if (!data)
		return ;
	safe_mutex_destroy(&data->print_mutex);
	safe_mutex_destroy(&data->state_mutex);
	safe_mutex_destroy(&data->monitor_mutex);
	if (data->forks)
	{
		i = 0;
		while (i < data->philo_count)
		{
			safe_mutex_destroy(&data->forks[i].mutex);
			i++;
		}
	}
	if (data->philos)
	{
		i = 0;
		while (i < data->philo_count)
		{
			safe_mutex_destroy(&data->philos[i].meal_mutex);
			i++;
		}
	}
}

void	cleanup_memory(t_data *data)
{
	if (!data)
		return ;
	if (data->forks)
	{
		free(data->forks);
		data->forks = NULL;
	}
	if (data->philos)
	{
		free(data->philos);
		data->philos = NULL;
	}
}

void	cleanup_all(t_data *data)
{
	if (!data)
		return ;
	cleanup_mutexes(data);
	cleanup_memory(data);
}
