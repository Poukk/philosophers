/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 15:59:16 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 16:02:25 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	precise_usleep(long duration_ms, t_data *data)
{
	long	start_time;
	long	current_time;

	start_time = get_time_ms();
	while (!is_simulation_end(data))
	{
		current_time = get_time_ms();
		if (current_time - start_time >= duration_ms)
			break ;
		usleep(500);
	}
}

long	time_since_start(t_data *data)
{
	return (get_time_ms() - data->start_time);
}

void	precise_sleep(long duration_ms)
{
	long	start_time;
	long	current_time;

	start_time = get_time_ms();
	while (1)
	{
		current_time = get_time_ms();
		if (current_time - start_time >= duration_ms)
			break ;
		usleep(500);
	}
}

long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	get_time_diff(long start_time)
{
	return (get_time_ms() - start_time);
}
