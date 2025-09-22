/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:04:49 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:24:30 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		precise_sleep(1);
	while (!should_stop(philo) && !philo->is_full)
	{
		if (!take_forks(philo))
			break ;
		eat(philo);
		release_forks(philo);
		if (should_stop(philo) || philo->is_full)
			break ;
		_sleep(philo);
		if (should_stop(philo) || philo->is_full)
			break ;
		think(philo);
	}
	return (NULL);
}

void	*single_philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	safe_mutex_lock(&philo->l_fork->mutex);
	safe_print(philo->data, philo->id, ACTION_FORK);
	precise_usleep(philo->data->time_to_die, philo->data);
	safe_mutex_unlock(&philo->l_fork->mutex);
	return (NULL);
}

void	eat(t_philo *philo)
{
	if (should_stop(philo))
		return ;
	safe_print(philo->data, philo->id, ACTION_EAT);
	update_meal_data(philo);
	precise_usleep(philo->data->time_to_eat, philo->data);
}

void	_sleep(t_philo *philo)
{
	if (should_stop(philo))
		return ;
	safe_print(philo->data, philo->id, ACTION_SLEEP);
	precise_usleep(philo->data->time_to_sleep, philo->data);
}

void	think(t_philo *philo)
{
	if (should_stop(philo))
		return ;
	safe_print(philo->data, philo->id, ACTION_THINK);
}
