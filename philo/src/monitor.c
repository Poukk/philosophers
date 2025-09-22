/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:01:59 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:21:30 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	check_death_condition(t_philo *philo, long current_time)
{
	long	time_since_meal;

	safe_mutex_lock(&philo->meal_mutex);
	time_since_meal = current_time - philo->last_meal_time;
	safe_mutex_unlock(&philo->meal_mutex);
	return (time_since_meal >= philo->data->time_to_die);
}

bool	check_philosopher_death(t_philo *philo)
{
	long	current_time;

	current_time = get_time_ms();
	if (check_death_condition(philo, current_time))
	{
		end_simulation(philo->data);
		safe_print_death(philo->data, philo->id);
		return (true);
	}
	return (false);
}

bool	check_all_full(t_data *data)
{
	int	full_count;

	if (data->max_meals == -1)
		return (false);
	safe_mutex_lock(&data->state_mutex);
	full_count = data->full_philosophers;
	safe_mutex_unlock(&data->state_mutex);
	return (full_count >= data->philo_count);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!is_simulation_end(data))
	{
		i = 0;
		while (i < data->philo_count && !is_simulation_end(data))
		{
			if (check_philosopher_death(&data->philos[i]))
				return (NULL);
			i++;
		}
		if (check_all_full(data))
		{
			end_simulation(data);
			return (NULL);
		}
		usleep(DEATH_CHECK_FREQ);
	}
	return (NULL);
}

void	end_simulation(t_data *data)
{
	safe_mutex_lock(&data->state_mutex);
	data->simulation_end = true;
	safe_mutex_unlock(&data->state_mutex);
}
