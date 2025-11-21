/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:56:42 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:56:45 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_mutexes(t_data *data)
{
	int	i;

	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->data_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->meal_mutex, NULL) != 0)
		return (1);
	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

void	assign_forks(t_data *data, int i)
{
	if (i == 0)
	{
		data->philos[i].left_fork = &data->forks[data->nb_philos - 1];
		data->philos[i].right_fork = &data->forks[0];
	}
	else
	{
		data->philos[i].left_fork = &data->forks[i - 1];
		data->philos[i].right_fork = &data->forks[i];
	}
}

void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = data->start_time;
		data->philos[i].data = data;
		assign_forks(data, i);
		i++;
	}
}

int	init_data(t_data *data)
{
	data->start_time = get_time();
	if (data->start_time == -1)
	{
		printf("Error: Failed to get current time.\n");
		return (1);
	}
	if (init_mutexes(data) != 0)
	{
		printf("Error: Failed to initialize mutexes.\n");
		return (1);
	}
	init_philos(data);
	return (0);
}
