/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synchronization.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 15:59:48 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:21:32 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	start_simulation(t_data *data)
{
	data->start_time = get_time_ms();
	if (!create_philosopher_threads(data))
		return (false);
	if (!create_monitor_thread(data))
	{
		data->simulation_end = true;
		join_all_threads(data);
		return (false);
	}
	return (true);
}

bool	create_philosopher_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		data->philos[i].last_meal_time = data->start_time;
		if (data->philo_count == 1)
		{
			if (pthread_create(&data->philos[i].thread, NULL,
					single_philosopher_routine, &data->philos[i]) != 0)
				return (false);
		}
		else
		{
			if (pthread_create(&data->philos[i].thread, NULL,
					philosopher_routine, &data->philos[i]) != 0)
				return (false);
		}
		i++;
	}
	return (true);
}

bool	create_monitor_thread(t_data *data)
{
	if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data) != 0)
		return (false);
	return (true);
}

void	join_all_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	pthread_join(data->monitor_thread, NULL);
}

bool	is_simulation_end(t_data *data)
{
	bool	end;

	safe_mutex_lock(&data->state_mutex);
	end = data->simulation_end;
	safe_mutex_unlock(&data->state_mutex);
	return (end);
}
