/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:58:16 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:58:18 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	validate_basic_args(t_data *data)
{
	if (data->nb_philos <= 0)
	{
		printf("Error: Number of philosophers must be at least 1.\n");
		return (1);
	}
	if (data->time_to_die <= 0)
	{
		printf("Error: time_to_die must be greater than 0.\n");
		return (1);
	}
	if (data->time_to_eat <= 0)
	{
		printf("Error: time_to_eat must be greater than 0.\n");
		return (1);
	}
	return (0);
}

int	validate_args(t_data *data)
{
	if (validate_basic_args(data) != 0)
		return (1);
	if (data->time_to_sleep <= 0)
	{
		printf("Error: time_to_sleep must be greater than 0.\n");
		return (1);
	}
	if (data->meals_required != -1 && data->meals_required <= 0)
	{
		printf("Error: number_of_times_each_philosopher_must_eat "
			"must be at least 1.\n");
		return (1);
	}
	return (0);
}
