/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alexanfe <alexanfe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 14:55:16 by alexanfe          #+#    #+#             */
/*   Updated: 2025/09/22 15:33:38 by alexanfe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	parse_arguments(int argc, char **argv, t_data *data)
{
	if (argc < 5 || argc > 6)
		return (false);
	if (!validate_positive_number(argv[1])
		|| !validate_positive_number(argv[2])
		|| !validate_positive_number(argv[3])
		|| !validate_positive_number(argv[4]))
		return (false);
	data->philo_count = (int)ft_atol(argv[1]);
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_eat = ft_atol(argv[3]);
	data->time_to_sleep = ft_atol(argv[4]);
	if (argc == 6)
	{
		if (!validate_positive_number(argv[5]))
			return (false);
		data->max_meals = ft_atol(argv[5]);
	}
	else
		data->max_meals = -1;
	return (validate_parameters(data));
}

bool	validate_parameters(t_data *data)
{
	if (data->philo_count < 1 || data->philo_count > MAX_PHILOSOPHERS)
		return (false);
	if (data->time_to_die < MIN_TIME_MS
		|| data->time_to_eat < MIN_TIME_MS
		||data->time_to_sleep < MIN_TIME_MS)
		return (false);
	if (data->max_meals != -1 && data->max_meals < 0)
		return (false);
	return (true);
}

void	print_usage(void)
{
	printf("Usage: ./philo philo_count time_to_die \
		time_to_eat time_to_sleep [max_meals]\n\n");
	printf("Parameters:\n");
	printf("  philo_count  : Number of philosophers (1-%d)\n",
		MAX_PHILOSOPHERS);
	printf("  time_to_die  : Time before a philosopher dies (>=%d ms)\n",
		MIN_TIME_MS);
	printf("  time_to_eat  : Time to eat (>=%d ms)\n", MIN_TIME_MS);
	printf("  time_to_sleep: Time to sleep (>=%d ms)\n", MIN_TIME_MS);
	printf("  max_meals    : Maximum meals per philosopher (optional, >0)\n\n");
	printf("Examples:\n");
	printf("  ./philo 5 800 200 200      # 5 philosophers, unlimited meals\n");
	printf("  ./philo 5 800 200 200 7    # 5 philosophers, 7 meals each\n");
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (!parse_arguments(argc, argv, &data))
	{
		print_usage();
		return (ERROR_ARGS);
	}
	if (!init_data(&data))
	{
		printf("Error: Failed to initialize simulation data\n");
		return (ERROR_MALLOC);
	}
	if (!start_simulation(&data))
	{
		printf("Error: Failed to start simulation\n");
		cleanup_all(&data);
		return (ERROR_THREAD_CREATE);
	}
	join_all_threads(&data);
	cleanup_all(&data);
	return (ERROR_NONE);
}
