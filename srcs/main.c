/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:56:55 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:56:56 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_error(char *msg)
{
	printf("Error: %s\n", msg);
}

static void	print_usage(void)
{
	printf("Usage: ./philo number_of_philosophers time_to_die ");
	printf("time_to_eat time_to_sleep ");
	printf("[number_of_times_each_philosopher_must_eat]\n");
}

static int	handle_single_philo(t_data *data)
{
	printf("0 1 has taken a fork\n");
	usleep(data->time_to_die * 1000);
	printf("%ld 1 died\n", data->time_to_die);
	return (0);
}

static int	bootstrap(t_data *data, int argc, char **argv)
{
	if (argc < 5 || argc > 6)
	{
		print_error("Invalid number of arguments.");
		print_usage();
		return (1);
	}
	memset(data, 0, sizeof(t_data));
	if (parse_args(argc, argv, data) != 0)
		return (1);
	if (init_data(data) != 0)
		return (1);
	if (data->nb_philos == 1)
		return (handle_single_philo(data));
	if (start_simulation(data) != 0)
	{
		cleanup(data);
		return (1);
	}
	cleanup(data);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	return (bootstrap(&data, argc, argv));
}
