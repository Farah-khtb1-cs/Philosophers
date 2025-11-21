/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 08:57:51 by fel-khat          #+#    #+#             */
/*   Updated: 2025/09/22 08:57:53 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	philosopher_init_timing(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_meal_time = philo->data->start_time;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat * 0.9);
	else if (philo->data->nb_philos > 4 && philo->id % 3 == 0)
		ft_usleep(philo->data->time_to_eat * 0.3);
}

void	philosopher_think(t_philo *philo)
{
	print_status(philo, "is thinking");
	if (philo->data->nb_philos % 2 == 1)
	{
		if (philo->data->time_to_eat * 2 > philo->data->time_to_sleep)
			ft_usleep((philo->data->time_to_eat * 2)
				- philo->data->time_to_sleep);
	}
}

void	print_simulation_info(t_data *data)
{
	printf("Starting Philosophers Simulation\n");
	printf("%d philosophers, %ldms to die, %ldms to eat, %ldms to sleep\n",
		data->nb_philos, data->time_to_die, data->time_to_eat,
		data->time_to_sleep);
	if (data->meals_required != -1)
		printf("Each philosopher must eat %d times\n",
			data->meals_required);
	printf("=======================================================");
	printf("=========\n");
}

int	create_philosopher_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philosopher_routine, &data->philos[i]) != 0)
		{
			printf("Error: Failed to create thread for philosopher %d.\n",
				i + 1);
			return (1);
		}
		i++;
	}
	return (0);
}

void	join_philosopher_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
}
