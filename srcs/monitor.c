/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:57:28 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:58:54 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_philosopher_death(t_data *data, int i)
{
	long	current_time;
	long	time_since_meal;

	pthread_mutex_lock(&data->meal_mutex);
	current_time = get_time();
	time_since_meal = current_time - data->philos[i].last_meal_time;
	if (time_since_meal >= data->time_to_die)
	{
		pthread_mutex_unlock(&data->meal_mutex);
		pthread_mutex_lock(&data->data_mutex);
		data->simulation_stop = 1;
		pthread_mutex_unlock(&data->data_mutex);
		pthread_mutex_lock(&data->print_mutex);
		printf("%ld %d died\n", current_time - data->start_time,
			data->philos[i].id);
		pthread_mutex_unlock(&data->print_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->meal_mutex);
	return (0);
}

int	check_death(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		if (check_philosopher_death(data, i))
			return (1);
		i++;
	}
	return (0);
}

int	count_finished_philos(t_data *data)
{
	int	i;
	int	philos_done;

	philos_done = 0;
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->meal_mutex);
		if (data->philos[i].meals_eaten >= data->meals_required)
			philos_done++;
		pthread_mutex_unlock(&data->meal_mutex);
		i++;
	}
	return (philos_done);
}

int	check_meals_complete(t_data *data)
{
	int	philos_done;

	if (data->meals_required == -1)
		return (0);
	philos_done = count_finished_philos(data);
	if (philos_done >= data->nb_philos)
	{
		pthread_mutex_lock(&data->data_mutex);
		data->simulation_stop = 1;
		pthread_mutex_unlock(&data->data_mutex);
		return (1);
	}
	return (0);
}

void	monitor_philosophers(t_data *data)
{
	while (1)
	{
		if (check_death(data))
			break ;
		if (check_meals_complete(data))
			break ;
		usleep(500);
	}
}
