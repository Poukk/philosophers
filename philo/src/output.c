/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 16:00:36 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:00:43 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static const char	*get_action_string(t_action action)
{
	if (action == ACTION_FORK)
		return ("has taken a fork");
	else if (action == ACTION_EAT)
		return ("is eating");
	else if (action == ACTION_SLEEP)
		return ("is sleeping");
	else if (action == ACTION_THINK)
		return ("is thinking");
	else if (action == ACTION_DIED)
		return ("died");
	return ("unknown action");
}

static const char	*get_action_color(t_action action)
{
	if (action == ACTION_FORK)
		return (YELLOW);
	else if (action == ACTION_EAT)
		return (GREEN);
	else if (action == ACTION_SLEEP)
		return (BLUE);
	else if (action == ACTION_THINK)
		return (CYAN);
	else if (action == ACTION_DIED)
		return (RED);
	return (WHITE);
}

void	safe_print(t_data *data, int philo_id, t_action action)
{
	long		timestamp;
	const char	*action_str;
	const char	*color;

	safe_mutex_lock(&data->print_mutex);
	if (data->simulation_end && action != ACTION_DIED)
	{
		safe_mutex_unlock(&data->print_mutex);
		return ;
	}
	timestamp = time_since_start(data);
	action_str = get_action_string(action);
	if (data->debug_mode)
	{
		color = get_action_color(action);
		printf("%s%ld %d %s%s\n", color, timestamp, philo_id,
			action_str, RESET);
	}
	else
		printf("%ld %d %s\n", timestamp, philo_id, action_str);
	safe_mutex_unlock(&data->print_mutex);
}

void	safe_print_death(t_data *data, int philo_id)
{
	long	timestamp;

	safe_mutex_lock(&data->print_mutex);
	timestamp = time_since_start(data);
	if (data->debug_mode)
		printf("%s%ld %d died%s\n", RED, timestamp, philo_id, RESET);
	else
		printf("%ld %d died\n", timestamp, philo_id);
	safe_mutex_unlock(&data->print_mutex);
}
