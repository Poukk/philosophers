/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:00:07 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:24:12 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	update_meal_data(t_philo *philo)
{
	safe_mutex_lock(&philo->meal_mutex);
	philo->last_meal_time = get_time_ms();
	philo->meal_count++;
	if (philo->data->max_meals != -1
		&& philo->meal_count >= philo->data->max_meals)
	{
		philo->is_full = true;
		safe_mutex_lock(&philo->data->state_mutex);
		philo->data->full_philosophers++;
		safe_mutex_unlock(&philo->data->state_mutex);
	}
	safe_mutex_unlock(&philo->meal_mutex);
}

bool	take_forks(t_philo *philo)
{
	if (should_stop(philo))
		return (false);
	safe_mutex_lock(&philo->l_fork->mutex);
	safe_print(philo->data, philo->id, ACTION_FORK);
	if (philo->r_fork == NULL)
	{
		safe_mutex_unlock(&philo->l_fork->mutex);
		return (false);
	}
	if (should_stop(philo))
	{
		safe_mutex_unlock(&philo->l_fork->mutex);
		return (false);
	}
	safe_mutex_lock(&philo->r_fork->mutex);
	safe_print(philo->data, philo->id, ACTION_FORK);
	return (true);
}

void	release_forks(t_philo *philo)
{
	if (philo->r_fork)
		safe_mutex_unlock(&philo->r_fork->mutex);
	safe_mutex_unlock(&philo->l_fork->mutex);
}

bool	should_stop(t_philo *philo)
{
	return (is_simulation_end(philo->data));
}
